#include "leds.h"
#define PI 3.14159265359
#define NUM_PATTERNS count_of(pattern_table)

u8 *current_buffer_pixel;

void put_pixel_x(u8 *buffer, size_t x, uint32_t pixel_grb) {
	buffer += 4 * x;
	buffer[1] = pixel_grb & 0xffu;
	buffer[2] = (pixel_grb >> 8u) & 0xffu;
	buffer[3] = (pixel_grb >> 16u) & 0xffu;
}

void add_pixel_x(u8 *buffer, size_t x, uint32_t pixel_grb) {
	u16 tmp;
	buffer += 4 * x;
	tmp = pixel_grb & 0xffu + buffer[1];
	buffer[1] = (tmp > 255) ? 255 : tmp;
	tmp = ((pixel_grb >> 8u) & 0xffu) + buffer[2];
	buffer[2] = (tmp > 255) ? 255 : tmp;
	tmp = ((pixel_grb >> 16u) & 0xffu) + buffer[3];
	buffer[3] = (tmp > 255) ? 255 : tmp;
}

void put_pixel_xy(u8 *buffer, size_t x, size_t y, uint32_t pixel_grb) {
  const uint8_t XYTable[] = {
    29,  30,  89,  90, 149, 150, 209, 210,
    28,  31,  88,  91, 148, 151, 208, 211,
    27,  32,  87,  92, 147, 152, 207, 212,
    26,  33,  86,  93, 146, 153, 206, 213,
    25,  34,  85,  94, 145, 154, 205, 214,
    24,  35,  84,  95, 144, 155, 204, 215,
    23,  36,  83,  96, 143, 156, 203, 216,
    22,  37,  82,  97, 142, 157, 202, 217,
    21,  38,  81,  98, 141, 158, 201, 218,
    20,  39,  80,  99, 140, 159, 200, 219,
    19,  40,  79, 100, 139, 160, 199, 220,
    18,  41,  78, 101, 138, 161, 198, 221,
    17,  42,  77, 102, 137, 162, 197, 222,
    16,  43,  76, 103, 136, 163, 196, 223,
    15,  44,  75, 104, 135, 164, 195, 224,
    14,  45,  74, 105, 134, 165, 194, 225,
    13,  46,  73, 106, 133, 166, 193, 226,
    12,  47,  72, 107, 132, 167, 192, 227,
    11,  48,  71, 108, 131, 168, 191, 228,
    10,  49,  70, 109, 130, 169, 190, 229,
     9,  50,  69, 110, 129, 170, 189, 230,
     8,  51,  68, 111, 128, 171, 188, 231,
     7,  52,  67, 112, 127, 172, 187, 232,
     6,  53,  66, 113, 126, 173, 186, 233,
     5,  54,  65, 114, 125, 174, 185, 234,
     4,  55,  64, 115, 124, 175, 184, 235,
     3,  56,  63, 116, 123, 176, 183, 236,
     2,  57,  62, 117, 122, 177, 182, 237,
     1,  58,  61, 118, 121, 178, 181, 238,
     0,  59,  60, 119, 120, 179, 180, 239
  };

  assert(x < PIXELS_X);
  assert(y < PIXELS_Y);
  uint8_t i = ((PIXELS_Y - 1 - y) * PIXELS_X) + x;
  put_pixel_x(buffer, XYTable[i], pixel_grb);
}

void add_pixel_xy(u8 *buffer, size_t x, size_t y, uint32_t pixel_grb) {
  const uint8_t XYTable[] = {
    29,  30,  89,  90, 149, 150, 209, 210,
    28,  31,  88,  91, 148, 151, 208, 211,
    27,  32,  87,  92, 147, 152, 207, 212,
    26,  33,  86,  93, 146, 153, 206, 213,
    25,  34,  85,  94, 145, 154, 205, 214,
    24,  35,  84,  95, 144, 155, 204, 215,
    23,  36,  83,  96, 143, 156, 203, 216,
    22,  37,  82,  97, 142, 157, 202, 217,
    21,  38,  81,  98, 141, 158, 201, 218,
    20,  39,  80,  99, 140, 159, 200, 219,
    19,  40,  79, 100, 139, 160, 199, 220,
    18,  41,  78, 101, 138, 161, 198, 221,
    17,  42,  77, 102, 137, 162, 197, 222,
    16,  43,  76, 103, 136, 163, 196, 223,
    15,  44,  75, 104, 135, 164, 195, 224,
    14,  45,  74, 105, 134, 165, 194, 225,
    13,  46,  73, 106, 133, 166, 193, 226,
    12,  47,  72, 107, 132, 167, 192, 227,
    11,  48,  71, 108, 131, 168, 191, 228,
    10,  49,  70, 109, 130, 169, 190, 229,
     9,  50,  69, 110, 129, 170, 189, 230,
     8,  51,  68, 111, 128, 171, 188, 231,
     7,  52,  67, 112, 127, 172, 187, 232,
     6,  53,  66, 113, 126, 173, 186, 233,
     5,  54,  65, 114, 125, 174, 185, 234,
     4,  55,  64, 115, 124, 175, 184, 235,
     3,  56,  63, 116, 123, 176, 183, 236,
     2,  57,  62, 117, 122, 177, 182, 237,
     1,  58,  61, 118, 121, 178, 181, 238,
     0,  59,  60, 119, 120, 179, 180, 239
  };

  assert(x < PIXELS_X);
  assert(y < PIXELS_Y);
  uint8_t i = ((PIXELS_Y - 1 - y) * PIXELS_X) + x;
  add_pixel_x(buffer, XYTable[i], pixel_grb);
}


static inline uint32_t urgb_u32(uint8_t r, uint8_t g, uint8_t b) {
    return
            ((uint32_t) (g) << 16) |
            ((uint32_t) (r) << 8) |
            (uint32_t) (b);
}

u32 hsv_u32(float H, float S, float V) {
	float r, g, b;
	
	float h = H / 360;
	float s = S / 100;
	float v = V / 100;
	
	int i = floor(h * 6);
	float f = h * 6 - i;
	float p = v * (1 - s);
	float q = v * (1 - f * s);
	float t = v * (1 - (1 - f) * s);
	
	switch (i % 6) {
		case 0: r = v, g = t, b = p; break;
		case 1: r = q, g = v, b = p; break;
		case 2: r = p, g = v, b = t; break;
		case 3: r = p, g = q, b = v; break;
		case 4: r = t, g = p, b = v; break;
		case 5: r = v, g = p, b = q; break;
	}
	
	return urgb_u32(r * 255, g * 255, b * 255);
}

static void pattern_snakes(u8 *buffer, u64 t, float *dmx_channels) {
    for (uint i = 0; i < NUM_PIXELS; ++i) {
        uint x = (i + (t >> 1)) % 64;
        if (x < 10)
            put_pixel_x(buffer, i, urgb_u32(0xff, 0, 0));
        else if (x >= 15 && x < 25)
            put_pixel_x(buffer, i, urgb_u32(0, 0xff, 0));
        else if (x >= 30 && x < 40)
            put_pixel_x(buffer, i, urgb_u32(0, 0, 0xff));
        else
            put_pixel_x(buffer, i, 0);
    }
}

static void pattern_random(u8 *buffer, u64 t, float *dmx_channels) {
    if (t % 8)
        return;
    for (uint i = 0; i < NUM_PIXELS; ++i)
        put_pixel_x(buffer, i, rand());
}

static void pattern_sparkle(u8 *buffer, u64 t, float *dmx_channels) {
    if (t % 8)
        return;
    for (uint i = 0; i < NUM_PIXELS; ++i)
        put_pixel_x(buffer, i, rand() % 16 ? 0 : 0xffffffff);
}

static void pattern_greys(u8 *buffer, u64 t, float *dmx_channels) {
    uint max = 100; // let's not draw too much current!
    t %= max;
    for (uint i = 0; i < NUM_PIXELS; ++i) {
        put_pixel_x(buffer, i, t * 0x10101);
        if (++t >= max) t = 0;
    }
}

static void blank_screen(u8 *buffer) {
	for (uint i = 0; i < NUM_PIXELS; i++) {
		put_pixel_x(buffer, i, 0);
	}
}

static void pattern_blank(u8 *buffer, u64 t, float *dmx_channels) {
	(void)t;
	blank_screen(buffer);
}

static void pattern_solid(u8 *buffer, u64 t, float *dmx_channels) {
	unsigned char r = 255;
	unsigned char g = 255;
	unsigned char b = 255;

	(void)t;
    for (uint i = 0; i < NUM_PIXELS; ++i) {
        put_pixel_x(buffer, i, urgb_u32(r, g, b));
    }
}

static inline float triangle(float x, float p) {
   	return 2. * abs(x / p - floor(x / p + 1. / 2.));
}

static inline float faster_edge(float x) {
	return pow(x, 3);
}

static void pattern_solid_breathe(u8 *buffer, u64 t, float *dmx_channels) {
	static u64 prev_t = 0;
	static float x = 0;

	float a = dmx_channels[4] / 255.;

	printf("here is chan 5: %f\n", dmx_channels[5]);
	x += (((float)(t - prev_t)) / 1000) * faster_edge((float)(dmx_channels[5]) / 256.);
	float p = 100;

	unsigned char r = dmx_channels[1] * (1. - (a * triangle(x, p)));
	unsigned char g = dmx_channels[2] * (1. - (a * triangle(x, p)));
	unsigned char b = dmx_channels[3] * (1. - (a * triangle(x, p)));

    for (uint i = 0; i < NUM_PIXELS; ++i) {
        put_pixel_x(buffer, i, urgb_u32(r, g, b));
    }

	prev_t = t;
}

#ifdef DONOTCOMPILE
static void pattern_sine_update_current_wave_params(wave_t *wave, float *dmx_channels, bool *dmx_chan_changed) {
	if (dmx_chan_changed[0])
		(void)0;
	if (dmx_chan_changed[1]) {
		wave->color_hue = dmx_channels[2];
	}
	if (dmx_chan_changed[2]) {
		wave->spread = dmx_channels[3];
	}
	if (dmx_chan_changed[3]) {
		wave->zoom.x = dmx_channels[4];
	}
	if (dmx_chan_changed[4]) {
		wave->freq = dmx_channels[5];
	}
	//TODO: Hardcore mode
}
#endif

const u32 meta_colors[] = {
	0x001000,
	0x000010,
	0x100000,
	0x101000,
	0x101010,
};

static u64 ui_shown_ts = 0;

static void simple_sine(u8 *buffer, u64 t, float *dmx_channels) {
	// fader 0: color
	// fader 1: spread
	// fader 2: speed
	// fader 3: zoom x
	// fader 4: zoom y
	// fader y: symetry
	static wave_t wave = {
		.cursor = 0.,
		.spread = 0.1,
		.freq = 0.,
		.amplitude = 1.,
		.color_cursor = 0.2,
	};
	static u64 prev_t = 0;
	float color_speed = float(dmx_channels[1]) / float(DMX_MAX_VALUE);
	wave.spread = float(dmx_channels[2]) / float(DMX_MAX_VALUE);
	if ((wave.spread) < 0.02)
		wave.spread = 0.02;
	float speed = dmx_channels[3] / float(DMX_MAX_VALUE);
	wave.freq = float(dmx_channels[4]) / float(DMX_MAX_VALUE);
	wave.amplitude = float(dmx_channels[5]) / float(DMX_MAX_VALUE);
	float symetry = float(dmx_channels[6]) / float(DMX_MAX_VALUE);
	blank_screen(buffer);

	speed *= speed;
	wave.cursor += (((float)(t - prev_t)) / 1000000) * speed * 2;

	wave.color_cursor += ((float)(t - prev_t)) / 1000000 * color_speed;
	float color_hue = (sin(wave.color_cursor) + 1) / 2.;
	
	float x;
	float y;
	float ni;
	float nj;

	float fx;

	float diff;
	float val;
	u32 color;
	for (uint i = 0; i < PIXELS_X; i++) {
		ni = float((PIXELS_X - 1) - i) / float(PIXELS_X - 1);
		for (uint j = 0; j < PIXELS_Y; j++) {
			nj = float(j) / float(PIXELS_Y - 1);

			// symetry
			if (symetry < 1./4.) {
				;
			}
			else if (symetry < 2. / 4.) {
				if (ni > 0.5)
					ni = 0.5 - (ni - 0.5);
			}
			else if (symetry < 3. / 4.) {
				if (nj > 0.5)
					nj = 0.5 - (nj - 0.5);
			}
			else {
				if (ni > 0.5)
					ni = 0.5 - (ni - 0.5);
				if (nj > 0.5)
					nj = 0.5 - (nj - 0.5);
			}

			x = wave.cursor + ni * 1.5 * wave.freq;
			fx = (cos(x * 6.28) * wave.amplitude + 1) / 2.;
			diff = (fx < nj) ? nj - fx : fx - nj;
			if (diff > wave.spread || wave.spread == 0.)
				val = 0;
			else
				val = 1. - diff / wave.spread;
			color = hsv_u32(360. * color_hue * (0.8 + val / 5), 100., 100 * val);
			put_pixel_xy(buffer, i, j, color);

		}
	}

	prev_t = t;
}

#ifdef DONOTCOMPILE
static void pattern_sine(u8 *buffer, u64 t, float *dmx_channels) {
	static u64 prev_t = 0;
	static float prev_meta = -1.;
	static wave_t first_wave = {
		.cursor = 0.,
		.spread = 255.,
		.color_hue = 255.,
	};
	static wave_t second_wave = {
		.cursor = 0.
	};
	static wave_t *waves[] = {&first_wave, &second_wave};
	wave_t *wave;
	static int n_waves = 2;

	bool dmx_chan_changed[DMX_NUM_CHANNELS] = {
		true, true, true, true, true, true
	};
	u32 color;
	float x;
	float fx;
	float y;
	float diff;
	float lum;

	pattern_sine_update_current_wave_params(&first_wave, dmx_channels, dmx_chan_changed);

	blank_screen(buffer);
	for (int wave_i = 0; wave_i < n_waves; wave_i++) {
		wave = waves[wave_i];
		wave->cursor += (((float)(t - prev_t)) / 10000) * faster_edge(wave->freq / 256.);
		
		for (uint i = 0; i < PIXELS_X; i++) {
			for (uint j = 0; j < PIXELS_Y; j++) {
				x = wave->cursor + i * 1.5 * (wave->zoom.x / DMX_MAX_VALUE);
				fx = (cos(x) + 1) / 2;
				y = (float)j / (PIXELS_Y - 1);

				if (fx < y) {
					diff = y - fx;
				}
				else {
					diff = fx - y;
				}

				lum = (1. - diff * ((DMX_MAX_VALUE -1 - wave->spread) / 5)); 
				if (lum > 0) {
					color = hsv_u32(360 * wave->color_hue / DMX_MAX_VALUE, 100, 100 * lum);
					int addition = 1;
					if (addition)
						add_pixel_xy(buffer, i, j, color);
					else
						put_pixel_xy(buffer, i, j, color);
				}
			}
		}
	}

	// draw UI
	float meta = dmx_channels[1];
	if (prev_meta >= 0 && prev_meta != meta) {
		ui_shown_ts = time_us_64();
	}
#define UI_SHOWN_TIMEOUT 1500000
	uint meta_state = dmx_channels[1] / (DMX_MAX_VALUE / 5);
	uint meta_i;
	if (ui_shown_ts + UI_SHOWN_TIMEOUT > time_us_64()) {
		for (uint j = 0; j < PIXELS_Y; j++) {
			meta_i = j / (PIXELS_Y / 5);
			color = meta_colors[meta_i];
			put_pixel_xy(buffer, 0, j, color);
			put_pixel_xy(buffer, PIXELS_X - 1, j, color);
		}
	}

	prev_meta = meta;
	prev_t = t;
}
#endif

const struct {
	pattern pat;
	const char *name;
} pattern_table[] = {
		{pattern_blank,  "Blank"},
        {pattern_snakes,  "Snakes!"},
        {pattern_random,  "Random data"},
        {pattern_sparkle, "Sparkles"},
        {pattern_greys,   "Greys"},
        {pattern_solid,  "Solid!"},
//        {pattern_sine, "Sine"},
		{pattern_solid_breathe, "Solid Breathe"},
};

void draw(uint8_t *buffer, volatile u8 *dmx_buffer, float *dmx_buffer_smooth) {
	u64 draw_start;

	uint pattern_index;
	draw_start = time_us_64();
	pattern_index = dmx_buffer[6] / (DMX_MAX_VALUE / NUM_PATTERNS);

	printf("pattern index: %d\ndmx buffer: %d\n", pattern_index, dmx_buffer[6]);
	printf("pattern: %s\n", pattern_table[pattern_index].name);
	simple_sine(buffer, time_us_64(), dmx_buffer_smooth);
	printf("draw time %d us\n", (u32)(time_us_64() - draw_start));
}
