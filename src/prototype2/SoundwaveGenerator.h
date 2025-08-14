#ifndef SOUNDWAVEGENERATOR_H
#define SOUNDWAVEGENERATOR_H

#define Pi 3.14159265

enum wave_type {
  SINE,
  SAWTOOTH,
  SQUARE,
  TRIANGLE
};

class SoundwaveGenerator {
  private:
    wave_type type;
    float frequency;
    float amplitude;
    float phase;
    float phase_increase;

  public:
    SoundwaveGenerator(wave_type wave_type, float frequency_, float amplitude_, float sample_rate) {
      type = wave_type;
      frequency = frequency_;
      amplitude = amplitude_;
      phase = 0;
      phase_increase = (2 * Pi * frequency) / sample_rate; // (pulsazione) / rate
    }

    void setAmplitude(float amplitude_) {
      if (amplitude_ < 0.0) amplitude_ = 0;
      if (amplitude_ > 1.0) amplitude_ = 1.0;
      amplitude = amplitude_;
    }

    float getValue() {
      float value;
      
      switch (type) {
        case wave_type::SINE: 
          value = sinf(phase) * amplitude;
          break;

        case wave_type::SAWTOOTH: 
          value = ((phase / (2 * Pi)) * 2.0 - 1.0) * amplitude;
          break;

        case wave_type::SQUARE:
          if (sinf(phase) >= 0) {
            value = amplitude;
          } else {
            value = -amplitude;
          }
          break;
          
        case wave_type::TRIANGLE:
          value = (2.0f * amplitude / Pi) * asinf(sinf(phase));
          break;
      }
      
      phase += phase_increase;
      if (phase > 2*Pi) phase -= 2*Pi;
      return value;
    }
};

#endif