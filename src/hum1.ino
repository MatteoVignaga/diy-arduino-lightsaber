#include <driver/i2s.h>
#include <math.h>

#define I2S_DOUT 25           // pin DIN
#define I2S_BCLK 26           // bit clock
#define I2S_LRC  27           // left-right clock
//e GAIN a GND

#define SAMPLE_RATE 44100     // Campioni al secondo, quanti campioni inviare in un secondo
#define TONE_FREQ   90.0f     // Frequenza base del "hum"
#define MOD_FREQ    0.7f      // Frequenza della modulazione in Hz (pulsazione)
#define MOD_DEPTH   0.2f      // Intensità della modulazione (0.0 - 1.0), quanto oscilla
#define BASE_GAIN   0.8f      // Volume base (0.0 - 1-0)
// NB: visto che il suono viene modulato con sinusoidi tra BASE_GAIN ± MOD_DEPTH, è importante che:
//  - BASE_GAIN + MOD_DEPTH <= 1
//  - BASE_GAIN - MOD_DEPTH >= 0

void setupI2S() {
  // configura protocollo I2S
  i2s_config_t i2s_config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),
    .sample_rate = SAMPLE_RATE,                             // frequenza dei samples
    .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
    .channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT,
    .communication_format = I2S_COMM_FORMAT_I2S_MSB,
    .intr_alloc_flags = 0,
    .dma_buf_count = 8,
    .dma_buf_len = 64,                                      // dimensione del dma buffer per ogni canale
    .use_apll = false,
    .tx_desc_auto_clear = true,
    .fixed_mclk = 0
  };

  // configura pin protocollo I2S
  i2s_pin_config_t pin_config = {
    .bck_io_num = I2S_BCLK,
    .ws_io_num = I2S_LRC,
    .data_out_num = I2S_DOUT,
    .data_in_num = I2S_PIN_NO_CHANGE
  };

  i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
  i2s_set_pin(I2S_NUM_0, &pin_config);
  i2s_zero_dma_buffer(I2S_NUM_0);
}

void setup() {
  setupI2S();
}

void loop() {
  static float phase = 0.0;             // Per tenere traccia della fase del suono
  static float modulation_phase = 0.0;  // Per tenere traccia della fase della modulazione

  // Incremento in radianti per ogni sample, 
  // dato da velocità angolare (2 * Pi * f) 
  // per il tempo trascorso tra ogni sample (1 / SAMPLE_RATE)
  const float phase_increase = 2 * PI * TONE_FREQ / SAMPLE_RATE;
  const float modulation_increase = 2 * PI * MOD_FREQ / SAMPLE_RATE;

  int16_t stereo_samples[2 * 64];

  for (int i = 0; i < 64; ++i) {
    // Calcolo della modulazione (onda sinusoidale tra BASE_GAIN ± MOD_DEPTH)
    float modulator = BASE_GAIN + MOD_DEPTH * sinf(modulation_phase);
    modulation_phase += modulation_increase;
    if (modulation_phase >= 2 * PI) modulation_phase -= 2 * PI;

    // Calcolo del campione audio
    float sample = sinf(phase) * modulator * 32767;
    phase += phase_increase;
    if (phase >= 2 * PI) phase -= 2 * PI;

    // Duplicazione del sample per i due canali
    int16_t s = (int16_t)sample;
    stereo_samples[2 * i] = s;
    stereo_samples[2 * i + 1] = s;
  }

  i2s_write(I2S_NUM_0, stereo_samples, sizeof(stereo_samples), NULL, portMAX_DELAY);
}
