#include "AudioTools.h"
#include "SoundwaveGenerator.h"
#include "Adafruit_MPU6050.h"
#include <Adafruit_Sensor.h>
#include <Wire.h>

Adafruit_MPU6050 mpu;         // default SDA a pin 21, SCL a pin 22
I2SStream i2s;                // crea un'istanza del flusso I2S
float sample_rate = 44100;    // qualità del suono
float base_amplitude = 0.2;   // amplitude delle frequenze da modulare
float volume = 1.0;           // da 0 a 1
int16_t buffer[256];          // buffer stereo di 256 campioni (128 coppie)

// hum1
/* #define WAVE_AMOUNT 5
SoundwaveGenerator waves[WAVE_AMOUNT] = {
  SoundwaveGenerator(SQUARE, 90.0, 0.2, sample_rate),
  SoundwaveGenerator(SAWTOOTH, 40.0, base_amplitude, sample_rate),  // da modulare
  SoundwaveGenerator(SQUARE, 60.0, base_amplitude, sample_rate),    // da modulare
  SoundwaveGenerator(TRIANGLE, 40.0, 1.0, sample_rate),
  SoundwaveGenerator(TRIANGLE, 40.0, 1.0, sample_rate)
}; */

// hum2
#define WAVE_AMOUNT 6
SoundwaveGenerator waves[WAVE_AMOUNT] = {
  SoundwaveGenerator(SINE, 99.0, 0.5, sample_rate),
  SoundwaveGenerator(SINE, 81.0, 0.5, sample_rate),
  SoundwaveGenerator(SINE, 120.0, 0.5, sample_rate),
  SoundwaveGenerator(SAWTOOTH, 110.0, base_amplitude, sample_rate), // da modulare
  SoundwaveGenerator(SAWTOOTH, 40.0, base_amplitude, sample_rate),  // da modulare
  SoundwaveGenerator(SAWTOOTH, 44.0, base_amplitude, sample_rate)   // da modulare
};

//hum 3
/* #define WAVE_AMOUNT 6
SoundwaveGenerator waves[WAVE_AMOUNT] = {
  SoundwaveGenerator(SINE, 150.0, 1.0, sample_rate),
  SoundwaveGenerator(SINE, 400.0, 0.5, sample_rate),
  SoundwaveGenerator(SINE, 600.0, 0.3, sample_rate),
  SoundwaveGenerator(SINE, 800.0, 0.15, sample_rate),
  SoundwaveGenerator(SAWTOOTH, 40.0, base_amplitude, sample_rate),  // da modulare
  SoundwaveGenerator(TRIANGLE, 45.0, base_amplitude, sample_rate)   // da modulare
}; */

void setup() {
  Serial.begin(115200);

  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    delay(1000);
  }

  // Configurazione mpu6050
  mpu.setAccelerometerRange(MPU6050_RANGE_4_G); // valore max accelerometro
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);      // valore max giroscopio
  mpu.setFilterBandwidth(MPU6050_BAND_10_HZ);   // smoothing

  // Tasking della lettura del MPU6050, farlo ad ogni tick interrompe 
  // la generazione audio. Lo stack size a 4096 minimizza le interruzioni
  // ma anche 2048 è decente.
  xTaskCreate(
    readMPU, 
    "Read mpu6050", 
    4096, 
    NULL, 
    1, 
    NULL
  );

  // Configurazione I2S
  auto cfg = i2s.defaultConfig(TX_MODE);
  cfg.sample_rate = sample_rate;                // definizione del suono
  cfg.bits_per_sample = 16;                     // qualità dei sample
  cfg.channels = 2;                             // stereo
  cfg.pin_bck = 26;                             // BCLK
  cfg.pin_ws  = 27;                             // LRC
  cfg.pin_data = 25;                            // DIN

  i2s.begin(cfg);
}

volatile float last_rotation = 0;           // ultimo sample misurato
unsigned long mpu_reading_interval = 100;   // ogni 100ms (~10Hz)

void readMPU(void* parameter) {
  while (true) {
    sensors_event_t accel, gyro, temp;
    if (mpu.getEvent(&accel, &gyro, &temp)) {
      float gx = gyro.gyro.x;
      float gy = gyro.gyro.y;
      float gz = gyro.gyro.z;
      last_rotation = max(abs(gx), max(abs(gy), abs(gz)));

      // modulazione basilare: modifico il alcune ampiezze in base al valore letto
      float modulation = last_rotation / 9; //la rotazione max misurabile dovrebbe essere circa 9rad/s
      waves[3].setAmplitude(base_amplitude + modulation);
      waves[4].setAmplitude(base_amplitude + modulation);
      waves[5].setAmplitude(base_amplitude + modulation);
    }
    //Serial.println(last_rotation);
    vTaskDelay(mpu_reading_interval / portTICK_RATE_MS);
  }
}

void loop() {

  for (int i = 0; i < 256; i += 2) {
    float sum = 0;
    for (int j = 0; j < WAVE_AMOUNT; j++) {
      sum += waves[j].getValue();
    }
    int16_t sample = (int16_t)(sum / WAVE_AMOUNT * 32767 * volume);
    //Serial.println(sample);   // NB: solo per debug visivo, rallenta troppo i sample
    buffer[i] = sample;         // Left
    buffer[i+1] = sample;       // Right
  }

  // Invio a I2S
  i2s.write((uint8_t*)buffer, sizeof(buffer));
}

