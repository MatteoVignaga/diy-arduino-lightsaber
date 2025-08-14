#include "AudioTools.h"
#include "SoundwaveGenerator.h"

I2SStream i2s;  // crea un'istanza del flusso I2S
float sample_rate = 44100;
float sound_freq = 40.0;
float volume = 1.0; // da 0 a 1

// hum1
#define WAVE_AMOUNT 5
SoundwaveGenerator waves[WAVE_AMOUNT] = {
  SoundwaveGenerator(SQUARE, 90.0, 0.4, sample_rate),
  SoundwaveGenerator(SAWTOOTH, 40.0, 0.6, sample_rate),
  SoundwaveGenerator(SQUARE, 60.0, 0.4, sample_rate),
  SoundwaveGenerator(TRIANGLE, 40.0, 1.0, sample_rate),
  SoundwaveGenerator(TRIANGLE, 40.0, 1.0, sample_rate)
};

/* // hum2
#define WAVE_AMOUNT 6
SoundwaveGenerator waves[WAVE_AMOUNT] = {
  SoundwaveGenerator(SINE, 99.0, 0.5, sample_rate),
  SoundwaveGenerator(SINE, 81.0, 0.5, sample_rate),
  SoundwaveGenerator(SINE, 120.0, 0.5, sample_rate),
  SoundwaveGenerator(SAWTOOTH, 110.0, 0.4, sample_rate),
  SoundwaveGenerator(SAWTOOTH, 40.0, 0.5, sample_rate),
  SoundwaveGenerator(SAWTOOTH, 44.0, 0.5, sample_rate)
}; */

int16_t buffer[256]; // buffer stereo di 256 campioni (128 coppie)

void setup() {
  Serial.begin(115200);

  // Impostazioni I2S
  auto cfg = i2s.defaultConfig(TX_MODE);
  cfg.sample_rate = sample_rate;  // definizione del suono
  cfg.bits_per_sample = 16;       // qualità dei sample
  cfg.channels = 2;               // stereo
  cfg.pin_bck = 26;               // BCLK
  cfg.pin_ws  = 27;               // LRC
  cfg.pin_data = 25;              // DIN

  i2s.begin(cfg);
}

void loop() {
  
  for (int i = 0; i < 256; i += 2) {
    float sum = 0;
    for (int j = 0; j < WAVE_AMOUNT; j++) {
      sum += waves[j].getValue();
    }
    int16_t sample = (int16_t)(sum / WAVE_AMOUNT * 32767);
    //Serial.println(sample); // NB: solo per debug visivo, rallenta troppo i sample
    buffer[i] = sample;     // Left
    buffer[i+1] = sample;   // Right
  }

  // Invio a I2S
  i2s.write((uint8_t*)buffer, sizeof(buffer));
}

