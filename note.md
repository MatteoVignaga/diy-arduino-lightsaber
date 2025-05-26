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

MV: okay allora faccio un ordine per sensore e speaker, così posso iniziare a scrivere la parte un po' più complessa del codice, visto che si testa facilmente scuotendo la breadboard su cui metto le cose.

ATRENT: esatto, intanto vediamo come usare i dati accelerometrici

MV: Però al momento ho un dubbio, gli speaker che vedo online richiedono 1-3W, che con i 3V*12mA dei pin è impossibile fornirgli, serve sempre un amplificatore.
I buzzer piezo invece funzionano direttamente con le board, ma sto avendo problemi ad avere un suono "basso" con le analogWrite. Con tone() sembra più semplice, ma il suono è molto differente dall'hum a cui miriamo, farò altri tentativi.

ATRENT: non analogWrite() ma digitalWrite() e sleep() in modo da scendere fino ai 30-40Hz, probabilmente si può fare con uno scheduler (quindi eliminando sleep)



Penso prenderò entrambe le alternative per fare dei test:
- Buzzer: già presente nel kit esp32. 
- [amplificatore](https://www.amazon.it/Heevhas-MAX98357-amplificatore-potenza-Raspberry/dp/B0DQZGTM59/ref=asc_df_B0DQZGTM59?mcid=e7e8165e64793b328a3650e5bcd503db&tag=googshopit-21&linkCode=df0&hvadid=734017324272&hvpos=&hvnetw=g&hvrand=7500481348439443693&hvpone=&hvptwo=&hvqmt=&hvdev=c&hvdvcmdl=&hvlocint=&hvlocphy=1008857&hvtargid=pla-2402587574830&psc=1&gad_source=1) (con header pins) + [speaker](https://www.amazon.it/Altoparlante-Magnete-Metallico-Altoparlanti-Multimediali/dp/B09MRK24PP/ref=asc_df_B09MRK24PP?mcid=b2edeea3c21b3a708193c0f724d16bf5&tag=googshopit-21&linkCode=df0&hvadid=700886612831&hvpos=&hvnetw=g&hvrand=13237305625243608970&hvpone=&hvptwo=&hvqmt=&hvdev=c&hvdvcmdl=&hvlocint=&hvlocphy=9198639&hvtargid=pla-1722129442517&psc=1&gad_source=1)
- [MPU6050](https://www.amazon.it/ARCELI-giroscopio-accelerometro-Accelerometer-Convertitore/dp/B07BVXN2GP/ref=asc_df_B07BVXN2GP?mcid=3aaafde9c6a03e4eb9ff709b7584034f&tag=googshopit-21&linkCode=df0&hvadid=700886147975&hvpos=&hvnetw=g&hvrand=5466124312965568745&hvpone=&hvptwo=&hvqmt=&hvdev=c&hvdvcmdl=&hvlocint=&hvlocphy=1008857&hvtargid=pla-928293154057&psc=1&gad_source=1) (con header pins)

## Fonti utili
cfr.
- https://www.youtube.com/watch?v=b3X4-MjrOfA - ottimo per cercare di ricreare il suono
- https://www.instructables.com/Arduino-Based-Lightsaber-With-Light-and-Sound-Effe/ - ho provato a capire l'implementazione del sorgente ma è complicatino da leggere oltre alcuni commenti in cirillico del main loop
- https://forum.arduino.cc/t/lightsaber-sound-synthesis/424537 - qui usano un prop shield, molto interessante considerando che è apposta per questo tipo di prop, ma non compatibili direttamente con esp32 (servirebbe qualche adapter board)
- https://www.reddit.com/r/arduino/comments/1863vjv/arduino_lightsaber_soundboard/ - una risposta a questo thread mi ha effettivamente aiutato a capire meglio il sorgente del secondo link
- https://en.wikipedia.org/wiki/Mains_hum - ah è *letteralmente* la frequenza della corrente di casa
- https://github.com/AlexGyver/EnglishProjects/tree/master/GyverSaber