# Note

## Strumenti da valutare

### LED
- Densità: 30/m (5V 10A) | 60/m (5V 20A) | 144/m (???) | striscia LED flessibile da 3m (24V 3A) \
<sub>*Valori per 5m di LED</sub>
- Lunghezza necessaria: online trovo da 91cm a 145cm di cui 25-27cm di impugnatura, direi di rimanere bassi
- Alimentazione: anche un caricatore USB moderno potrebbe bastare, dipende sempre dai LED

### Generazione suoni
Da ciò che ho capito, per trasmissione di dati audio le alternative sono:
- DAC diretto su un amplificatore + speaker, combinando varie frequenze si potrebbero ricreare i suoni;
- I2S per suoni di qualità maggiore, ma richiede hardware specifico;
Da lì subentra il lavoro per capire quali onde unire per generare gli effetti sonori di una spada laser, immagino esistano articoli a riguardo oppure si può andare per trial and error.



ATRENT: io proverei anche "brutalmente" facendo cliccare uno speaker con le digitalWrite, in fondo l'"hum" di base è solo il 50Hz della corrente di casa ;)

oppure generare una forma d'onda semplice (quadrata, pwm, triangolo), provando coi generatori online sembra che il triangolo sui 30-40 Hz vada benino

e poi si modulano volume (potendo) e frequenza (banale) in funzione dell'accelerometria

cfr.
- https://www.youtube.com/watch?v=b3X4-MjrOfA
- https://www.instructables.com/Arduino-Based-Lightsaber-With-Light-and-Sound-Effe/
- https://forum.arduino.cc/t/lightsaber-sound-synthesis/424537
- https://www.reddit.com/r/arduino/comments/1863vjv/arduino_lightsaber_soundboard/
- https://en.wikipedia.org/wiki/Mains_hum
- https://github.com/AlexGyver/EnglishProjects/tree/master/GyverSaber