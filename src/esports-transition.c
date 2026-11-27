#include <obs-module.h>
#include <graphics/image-file.h>
#include <graphics/vec2.h>
#include <graphics/vec4.h>
#include <util/bmem.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <plugin-support.h>

#define T(s) obs_module_text(s)

enum { LOGO_OPT, LOGO_POP, LOGO_SPIN, LOGO_TEAM };
struct style {
	const char *name;
	int logo;
};
struct style_set {
	const struct style *styles;
	int count;
	bool team;
};

static const struct style esports_styles[] = {{"Slash"},
					      {"Chevron"},
					      {"Hex"},
					      {"Shatter"},
					      {"Stripes"},
					      {"Glitch"},
					      {"Melt"},
					      {"Dissolve"},
					      {"Zoom"},
					      {"Sweep"},
					      {"Shockwave"},
					      {"Doors", LOGO_POP},
					      {"LogoWipe", LOGO_SPIN},
					      {"Panels"},
					      {"Flip"},
					      {"Circuit"},
					      {"TeamSplit", LOGO_TEAM},
					      {"Countdown"},
					      {"Killfeed"}};
static const struct style replay_styles[] = {{"Rewind"},    {"Freeze"}, {"Badge", LOGO_POP}, {"Focus"}, {"Shutter"},
					     {"FilmStrip"}, {"Pip"},    {"Spotlight"},       {"Reel"},  {"FastForward"},
					     {"LiveSnap"}};
#define SET(arr, team) {arr, (int)(sizeof(arr) / sizeof(*arr)), team}
static const struct style_set esports_set = SET(esports_styles, true);
static const struct style_set replay_set = SET(replay_styles, false);

struct esports {
	const struct style_set *set;
	obs_source_t *source;
	obs_source_t *sound;
	gs_effect_t *effect;
	gs_eparam_t *p_a, *p_b, *p_progress, *p_aspect, *p_res, *p_dir, *p_c1, *p_c2, *p_glow, *p_seed, *p_logo,
		*p_logo_alpha;
	gs_image_file_t logo[2];
	char *logo_path[2];
	struct vec4 c1, c2;
	struct vec2 dir;
	int style, active_style, easing;
	float glow, seed, logo_size;
	bool logo_all, has_sound, sound_active;
};

static float ease(int mode, float t)
{
	switch (mode) {
	case 1:
		return t * t * (3.0f - 2.0f * t);
	case 2:
		return t < 0.5f ? 4.0f * t * t * t : 1.0f - powf(2.0f - 2.0f * t, 3.0f) / 2.0f;
	case 3:
		return 1.0f - powf(1.0f - t, 3.0f);
	}
	return t;
}

static float clamp01(float x)
{
	return x < 0.0f ? 0.0f : x > 1.0f ? 1.0f : x;
}

static void load_logo(struct esports *es, int i, const char *path)
{
	if (es->logo_path[i] && strcmp(es->logo_path[i], path) == 0)
		return;
	bfree(es->logo_path[i]);
	es->logo_path[i] = bstrdup(path);
	obs_enter_graphics();
	gs_image_file_free(&es->logo[i]);
	obs_leave_graphics();
	if (!*path)
		return;
	gs_image_file_init(&es->logo[i], path);
	obs_enter_graphics();
	gs_image_file_init_texture(&es->logo[i]);
	obs_leave_graphics();
}

static void es_update(void *data, obs_data_t *s)
{
	struct esports *es = data;
	es->style = (int)obs_data_get_int(s, "style");
	es->easing = (int)obs_data_get_int(s, "easing");
	vec4_from_rgba(&es->c1, (uint32_t)obs_data_get_int(s, "color1") | 0xFF000000);
	vec4_from_rgba(&es->c2, (uint32_t)obs_data_get_int(s, "color2") | 0xFF000000);
	float a = RAD((float)obs_data_get_double(s, "angle"));
	vec2_set(&es->dir, cosf(a), sinf(a));
	es->glow = (float)obs_data_get_double(s, "glow") / 100.0f;
	es->logo_size = (float)obs_data_get_double(s, "logo_size") / 100.0f;
	es->logo_all = obs_data_get_bool(s, "logo_all");

	load_logo(es, 0, obs_data_get_string(s, "logo"));
	load_logo(es, 1, obs_data_get_string(s, "logo2"));

	const char *sound = obs_data_get_string(s, "sound");
	obs_data_t *ms = obs_data_create();
	obs_data_set_string(ms, "local_file", sound);
	obs_data_set_bool(ms, "is_local_file", true);
	obs_data_set_bool(ms, "looping", false);
	obs_data_set_bool(ms, "restart_on_activate", true);
	obs_source_update(es->sound, ms);
	obs_data_release(ms);
	obs_source_set_volume(es->sound, (float)obs_data_get_int(s, "volume") / 100.0f);
	es->has_sound = *sound != 0;
}

static void *es_create(obs_data_t *settings, obs_source_t *source, const struct style_set *set)
{
	char *file = obs_module_file("esports.effect");
	obs_enter_graphics();
	gs_effect_t *effect = gs_effect_create_from_file(file, NULL);
	obs_leave_graphics();
	bfree(file);
	if (!effect) {
		obs_log(LOG_ERROR, "failed to load esports.effect");
		return NULL;
	}

	struct esports *es = bzalloc(sizeof(*es));
	es->set = set;
	es->source = source;
	es->effect = effect;
#define P(name) gs_effect_get_param_by_name(effect, name)
	es->p_a = P("tex_a");
	es->p_b = P("tex_b");
	es->p_progress = P("progress");
	es->p_aspect = P("aspect");
	es->p_res = P("res");
	es->p_dir = P("dir");
	es->p_c1 = P("color1");
	es->p_c2 = P("color2");
	es->p_glow = P("glow");
	es->p_seed = P("seed");
	es->p_logo = P("logo_tex");
	es->p_logo_alpha = P("logo_alpha");
#undef P
	es->sound = obs_source_create_private("ffmpeg_source", "eSports Style Sound", NULL);
	es_update(es, settings);
	return es;
}

static void es_destroy(void *data)
{
	struct esports *es = data;
	if (es->sound_active)
		obs_source_remove_active_child(es->source, es->sound);
	obs_source_release(es->sound);
	obs_enter_graphics();
	gs_effect_destroy(es->effect);
	for (int i = 0; i < 2; i++) {
		gs_image_file_free(&es->logo[i]);
		bfree(es->logo_path[i]);
	}
	obs_leave_graphics();
	bfree(es);
}

static void draw_image(struct esports *es, gs_image_file_t *img, float x, float y, float h, float alpha, float rot)
{
	if (!img->texture)
		return;
	float w = h * (float)img->cx / (float)img->cy;
	gs_matrix_push();
	gs_matrix_translate3f(x, y, 0.0f);
	gs_matrix_rotaa4f(0.0f, 0.0f, 1.0f, rot);
	gs_matrix_translate3f(-w * 0.5f, -h * 0.5f, 0.0f);
	gs_effect_set_texture(es->p_logo, img->texture);
	gs_effect_set_float(es->p_logo_alpha, alpha);
	while (gs_effect_loop(es->effect, "DrawLogo"))
		gs_draw_sprite(img->texture, 0, (uint32_t)w, (uint32_t)h);
	gs_matrix_pop();
}

static void draw_logos(struct esports *es, float t, uint32_t cx, uint32_t cy)
{
	int mode = es->set->styles[es->active_style].logo;
	bool stinger = mode == LOGO_SPIN, team = mode == LOGO_TEAM;
	if (mode == LOGO_OPT && !es->logo_all)
		return;

	float in = stinger ? 0.12f : team ? 0.2f : 0.3f;
	float alpha = fminf(clamp01((t - in) / 0.1f), clamp01((1.0f - in - t) / 0.1f));
	if (alpha <= 0.0f)
		return;

	float k = clamp01((t - in) / 0.15f);
	float h = (float)cy * es->logo_size * (0.6f + 0.4f * k + 0.15f * sinf(k * (float)M_PI));
	float x = (float)cx * 0.5f, y = (float)cy * 0.5f;

	gs_blend_state_push();
	gs_enable_blending(true);
	gs_blend_function(GS_BLEND_SRCALPHA, GS_BLEND_INVSRCALPHA);
	if (team) {
		float dx = es->dir.x * 0.45f * (float)cy, dy = es->dir.y * 0.45f * (float)cy;
		draw_image(es, &es->logo[0], x - dx, y - dy, h * 0.8f, alpha, 0.0f);
		draw_image(es, es->logo[1].texture ? &es->logo[1] : &es->logo[0], x + dx, y + dy, h * 0.8f, alpha,
			   0.0f);
	} else {
		draw_image(es, &es->logo[0], x, y, h, alpha, stinger ? (k - 1.0f) * (float)M_PI : 0.0f);
	}
	gs_blend_state_pop();
}

static void es_draw(void *data, gs_texture_t *a, gs_texture_t *b, float t, uint32_t cx, uint32_t cy)
{
	struct esports *es = data;
	float p = ease(es->easing, t);
	struct vec2 res;
	vec2_set(&res, (float)cx, (float)cy);

	gs_effect_set_texture(es->p_a, a);
	gs_effect_set_texture(es->p_b, b);
	gs_effect_set_float(es->p_progress, p);
	gs_effect_set_float(es->p_aspect, (float)cx / (float)cy);
	gs_effect_set_vec2(es->p_res, &res);
	gs_effect_set_vec2(es->p_dir, &es->dir);
	gs_effect_set_vec4(es->p_c1, &es->c1);
	gs_effect_set_vec4(es->p_c2, &es->c2);
	gs_effect_set_float(es->p_glow, es->glow);
	gs_effect_set_float(es->p_seed, es->seed);
	while (gs_effect_loop(es->effect, es->set->styles[es->active_style].name))
		gs_draw_sprite(NULL, 0, cx, cy);

	draw_logos(es, p, cx, cy);
}

static void es_video_render(void *data, gs_effect_t *effect)
{
	UNUSED_PARAMETER(effect);
	struct esports *es = data;
	obs_transition_video_render(es->source, es_draw);
}

static float mix_a(void *data, float t)
{
	UNUSED_PARAMETER(data);
	return 1.0f - t;
}

static float mix_b(void *data, float t)
{
	UNUSED_PARAMETER(data);
	return t;
}

static bool es_audio_render(void *data, uint64_t *ts_out, struct obs_source_audio_mix *audio, uint32_t mixers,
			    size_t channels, size_t sample_rate)
{
	struct esports *es = data;
	bool ok = obs_transition_audio_render(es->source, ts_out, audio, mixers, channels, sample_rate, mix_a, mix_b);
	if (!es->sound_active || obs_source_audio_pending(es->sound))
		return ok;

	uint64_t ts = obs_source_get_audio_timestamp(es->sound);
	if (!ts)
		return ok;
	if (!*ts_out || ts < *ts_out)
		*ts_out = ts;

	struct obs_source_audio_mix child;
	obs_source_get_audio_mix(es->sound, &child);
	for (size_t mix = 0; mix < MAX_AUDIO_MIXES; mix++) {
		if (!(mixers & (1 << mix)))
			continue;
		for (size_t ch = 0; ch < channels; ch++) {
			float *out = audio->output[mix].data[ch];
			float *in = child.output[mix].data[ch];
			for (size_t i = 0; i < AUDIO_OUTPUT_FRAMES; i++)
				out[i] += in[i];
		}
	}
	return true;
}

static void es_enum_active(void *data, obs_source_enum_proc_t cb, void *param)
{
	struct esports *es = data;
	if (es->sound_active)
		cb(es->source, es->sound, param);
}

static void es_enum_all(void *data, obs_source_enum_proc_t cb, void *param)
{
	struct esports *es = data;
	if (es->sound)
		cb(es->source, es->sound, param);
}

static void es_start(void *data)
{
	struct esports *es = data;
	int n = es->set->count;
	es->active_style = es->style < 0 ? rand() % n : es->style % n;
	es->seed = (float)(rand() % 1000) / 10.0f;
	if (es->sound_active)
		obs_source_media_restart(es->sound);
	else if (es->has_sound)
		es->sound_active = obs_source_add_active_child(es->source, es->sound);
}

static void es_stop(void *data)
{
	struct esports *es = data;
	if (es->sound_active)
		obs_source_remove_active_child(es->source, es->sound);
	es->sound_active = false;
}

static obs_properties_t *es_properties(const struct style_set *set)
{
	obs_properties_t *pp = obs_properties_create();
	char key[32];

	obs_property_t *p = obs_properties_add_list(pp, "style", T("Style"), OBS_COMBO_TYPE_LIST, OBS_COMBO_FORMAT_INT);
	obs_property_list_add_int(p, T("Style.Random"), -1);
	for (int i = 0; i < set->count; i++) {
		snprintf(key, sizeof(key), "Style.%s", set->styles[i].name);
		obs_property_list_add_int(p, T(key), i);
	}

	p = obs_properties_add_list(pp, "easing", T("Easing"), OBS_COMBO_TYPE_LIST, OBS_COMBO_FORMAT_INT);
	for (int i = 0; i < 4; i++) {
		snprintf(key, sizeof(key), "Easing.%d", i);
		obs_property_list_add_int(p, T(key), i);
	}

	obs_properties_add_color(pp, "color1", T("PrimaryColor"));
	obs_properties_add_color(pp, "color2", T("SecondaryColor"));
	obs_properties_add_float_slider(pp, "angle", T("Angle"), 0.0, 360.0, 1.0);
	obs_properties_add_float_slider(pp, "glow", T("Glow"), 0.0, 10.0, 0.1);
	obs_properties_add_path(pp, "logo", T("Logo"), OBS_PATH_FILE, "Images (*.png *.jpg *.jpeg *.bmp *.gif *.webp)",
				NULL);
	if (set->team)
		obs_properties_add_path(pp, "logo2", T("Logo2"), OBS_PATH_FILE,
					"Images (*.png *.jpg *.jpeg *.bmp *.gif *.webp)", NULL);
	obs_properties_add_float_slider(pp, "logo_size", T("LogoSize"), 5.0, 100.0, 1.0);
	obs_properties_add_bool(pp, "logo_all", T("LogoAll"));
	obs_properties_add_path(pp, "sound", T("Sound"), OBS_PATH_FILE, "Audio (*.wav *.mp3 *.ogg *.flac *.m4a)", NULL);
	obs_properties_add_int_slider(pp, "volume", T("Volume"), 0, 100, 1);
	return pp;
}

static void es_defaults(obs_data_t *s)
{
	obs_data_set_default_int(s, "style", 0);
	obs_data_set_default_int(s, "easing", 2);
	obs_data_set_default_int(s, "color1", 0xFFFFC800);
	obs_data_set_default_int(s, "color2", 0xFF8000FF);
	obs_data_set_default_double(s, "angle", 0.0);
	obs_data_set_default_double(s, "glow", 2.0);
	obs_data_set_default_double(s, "logo_size", 35.0);
	obs_data_set_default_int(s, "volume", 80);
}

#define VARIANT(prefix, set_ptr, name_key)                                     \
	static void *prefix##_create(obs_data_t *s, obs_source_t *src)        \
	{                                                                      \
		return es_create(s, src, set_ptr);                             \
	}                                                                      \
	static const char *prefix##_name(void *unused)                         \
	{                                                                      \
		UNUSED_PARAMETER(unused);                                      \
		return T(name_key);                                            \
	}                                                                      \
	static obs_properties_t *prefix##_properties(void *unused)             \
	{                                                                      \
		UNUSED_PARAMETER(unused);                                      \
		return es_properties(set_ptr);                                 \
	}
VARIANT(style, &esports_set, "eSportsStyle")
VARIANT(replay, &replay_set, "eSportsReplay")

void register_transitions(void)
{
	struct obs_source_info info = {
		.id = "esports_style_transition",
		.type = OBS_SOURCE_TYPE_TRANSITION,
		.get_name = style_name,
		.create = style_create,
		.destroy = es_destroy,
		.update = es_update,
		.get_properties = style_properties,
		.get_defaults = es_defaults,
		.video_render = es_video_render,
		.audio_render = es_audio_render,
		.enum_active_sources = es_enum_active,
		.enum_all_sources = es_enum_all,
		.transition_start = es_start,
		.transition_stop = es_stop,
	};
	obs_register_source(&info);
	info.id = "esports_replay_transition";
	info.get_name = replay_name;
	info.create = replay_create;
	info.get_properties = replay_properties;
	obs_register_source(&info);
}
