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
Penso prenderò entrambe le alternative per fare dei test:
- Buzzer: già presente nel kit esp32. 
- [amplificatore](https://www.amazon.it/Heevhas-MAX98357-amplificatore-potenza-Raspberry/dp/B0DQZGTM59/ref=asc_df_B0DQZGTM59?mcid=e7e8165e64793b328a3650e5bcd503db&tag=googshopit-21&linkCode=df0&hvadid=734017324272&hvpos=&hvnetw=g&hvrand=7500481348439443693&hvpone=&hvptwo=&hvqmt=&hvdev=c&hvdvcmdl=&hvlocint=&hvlocphy=1008857&hvtargid=pla-2402587574830&psc=1&gad_source=1) (con header pins) + [speaker](https://www.amazon.it/Altoparlante-Magnete-Metallico-Altoparlanti-Multimediali/dp/B09MRK24PP/ref=asc_df_B09MRK24PP?mcid=b2edeea3c21b3a708193c0f724d16bf5&tag=googshopit-21&linkCode=df0&hvadid=700886612831&hvpos=&hvnetw=g&hvrand=13237305625243608970&hvpone=&hvptwo=&hvqmt=&hvdev=c&hvdvcmdl=&hvlocint=&hvlocphy=9198639&hvtargid=pla-1722129442517&psc=1&gad_source=1)
- [MPU6050](https://www.amazon.it/ARCELI-giroscopio-accelerometro-Accelerometer-Convertitore/dp/B07BVXN2GP/ref=asc_df_B07BVXN2GP?mcid=3aaafde9c6a03e4eb9ff709b7584034f&tag=googshopit-21&linkCode=df0&hvadid=700886147975&hvpos=&hvnetw=g&hvrand=5466124312965568745&hvpone=&hvptwo=&hvqmt=&hvdev=c&hvdvcmdl=&hvlocint=&hvlocphy=1008857&hvtargid=pla-928293154057&psc=1&gad_source=1) (con header pins)

ATRENT: esatto, intanto vediamo come usare i dati accelerometrici

MV: Però al momento ho un dubbio, gli speaker che vedo online richiedono 1-3W, che con i 3V*12mA dei pin è impossibile fornirgli, serve sempre un amplificatore.
I buzzer piezo invece funzionano direttamente con le board, ma sto avendo problemi ad avere un suono "basso" con le analogWrite. Con tone() sembra più semplice, ma il suono è molto differente dall'hum a cui miriamo, farò altri tentativi.

ATRENT: non analogWrite() ma digitalWrite() e sleep() in modo da scendere fino ai 30-40Hz, probabilmente si può fare con uno scheduler (quindi eliminando sleep)

MV: piccola svista, pensavo che la natura "a frequenza" della PWM con cui si generano i segnali analogici potesse facilitare la creazione del suono. Ho riprovato con una semplice concatenazione di digitalWrite + delay, ma anche qui il suono rimane troppo acuto anche a 20Hz, sembra una macchinetta per tagliare i capelli con il mal di gola. Più basso di così iniziano a sentirsi i singoli click.
Anche provando a renderlo un pò più dinamico "a riposo" con una frequenza che varia tra 30-50Hz è davvero di qualità molto bassa purtroppo. 
Questo è dovuto al fatto che il suono prodotto viene generato con un'onda quadra, mentre un suono più melodico è più complesso di così (fonte: [How Sound Works - The Physics of Sound Waves](https://youtu.be/QBYz82nS_xk?si=G_bZ3OKYSfZCMrt_) a 12:12). A noi interessa riprodurre un *timbro* (fonte: [How Speakers Make Sound](https://www.youtube.com/watch?v=RxdFP31QYAg&list=WL&index=2&t=255s)).

Ho passato la settimana a cercare di riprodurre un hum decente, ed al momento sono arrivato a ciò che può vedere nel file [hum1.ino](./hum1.ino). E' molto a basso livello, prima di cominciare il progetto speravo sarebbe bastato sommare qualche sinusoide come l'approssimazione tramite le serie di Taylor, ma il protocollo I2S non è banale come l'I2C (ed infatti ho scoperto dopo che non sono correlati). Continuerò a lavorarci su, testando librerie come AudioTools e ESP8266Audio per semplificare il codice. Se ha mai usato qualche libreria sono aperto a raccomandazioni.
Ho anche trovato un sito su cui si possono combinare onde differenti per ottenere un suono:
1) [primo tentativo](https://onlinetonegenerator.com/multiple-tone-generator.html?f[]=99&f[]=81&f[]=120&f[]=130&f[]=40&f[]=44&w[]=si&w[]=si&w[]=si&w[]=sa&w[]=sa&w[]=sa&v[]=50&v[]=50&v[]=50&v[]=53&v[]=42&v[]=55)
2) [secondo tentativo](https://onlinetonegenerator.com/multiple-tone-generator.html?f[]=90&f[]=40&f[]=60&f[]=40&f[]=40&w[]=sq&w[]=sa&w[]=sq&w[]=tr&w[]=tr&v[]=42&v[]=37&v[]=31&v[]=100&v[]=100)
Molto promettente, ma penso sia complesso implementare così tante sinusoidi.
Purtroppo non sono riuscito a testare i dati accelerometrici perchè, nel maldestro tentativo di collegarlo, penso di averlo bruciato. Però vedendo online il tipo di dati che si ottiene, si potrebbe semplicemente variare frequenza dell'hum e della modulazione in base ai valori di accelerazione angolare. Devo solo capire come calcolare un'accelerazione generica a partire dal vettore tridimensionale dell'accelerazione.

ATRENT: ottimo, strada giusta (per tutto intendo, approccio documentale+prototipale corretto)

MV: dopo una piccola pausa a causa di un esame, ho continuato a lavorare sul suono, ed ora si possono generare suoni complessi unendo onde differenti con una piccola classe che ho scritto, implementando i due hum complessi. Il risultato è molto migliore, lascio l'esempio nella directory [harmonized_hum](/harmonized_hum/). Ho anche usato la libreria arduino-audio-tools per facilitare l'utilizzo del protocollo. \
Ho anche fatto vari test con l'mpu: al momento penso la cosa più semplice sarebbe prendere il valore più alto tra le 3 dimensioni e modulare l'amplitude (sostanzialmente il volume) di alcune delle onde dell'hum. Nei prossimi giorni unirò le due cose. \

Side note: penso proverò a vedere se riesco ad effettuare una [Fourier Transform](https://en.wikipedia.org/wiki/Fourier_transform#Fourier_transform_on_function_spaces) su qualche suono vero di spade laser per vedere se riesco a scomporre il suono nelle sue frequenze, con il generatore che ho implementato sarebbe molto semplice unirle.

ATRENT: ottima idea

MV: ho unito lettura accelerometro + produzione suono, si trova tutto in [prototype1](/prototype1/). Ho lasciato 3 hums semplici ma abbastanza solidi. Per testarli, è necessario scommentarli e modificare la modulazione affinchè modifichi solo le onde giuste nell'array di onde sonore. \
La lettura del mpu è lentina e creava problemi con l'audio, quindi l'ho "taskata" ad una frequenza molto più bassa. Il risultato mi soddisfa abbastanza, ma sto ancora lavorando sul trovare una sintetizzazione audio migliore.

Mi è anche arrivata la striscia LED da 60 LED al metro, proverò ad integrare anche quella. I primi test li ho fatti alimentando solo 10 led con il pin VIN, successivamente spero di riuscire a collegarla tramite un caricatore normale, solo che non ho ben chiaro come fare a condividere il ground tra board e quello del caricatore. Immagino dovrei splittare il cavo?

MV: ho integrato anche la gestione del LED tramite la libreria FastLED, con un semplice bottone debounceato manualmente per cambiare colore. Il controllo è in una task apposita, volevo usare un'interrupt ma avrebbe complicato troppo il debouncing (non potendo usare millis() nell'ISR). \
Ho anche fatto dei test sull'alimentazione della striscia LED: riesco ad alimentare 90 LED (1.50m, 75cm quando piegati) con luminosità 50 su 255, nonostante un set di milliampere massimo a 300, quindi è facilmente alimentabile tramite VIN.

Dal punto di vista software, oltre a sintetizzare meglio l'hum, è rimasto solo un problema: i NACK I2C del mpu6050 creano una leggera interruzione nel suono, molto raramente portano anche al reboot, ma non riesco a risolvere. Lo stack assegnato alla task di lettura dovrebbe essere più che sufficiente, e la frequenza è relativamente bassa.

Mentre aspettavo il tubo in plexiglass opaco ho continuato a pianificare l'assemblaggio, e sono arrivato a questa "blueprint":
![](/img/Schematics%20per%20lightsaber.jpg)

Dubbi di cui tenere traccia per quando ne parleremo:
- quale colla utilizzare (non so se vadano bene tutte per componenti elettronici come il mpu6050)
- quali morsetti ad innesto possano andare bene (se vanno bene, non sono sicuro nemmeno di quello)
- sull'alimentazione dei LED, perchè il pin VIN come fonte non è esattamente una best practice (altrimenti si chiamerebbe VOUT)


## Fonti utili
cfr.
- https://www.youtube.com/watch?v=b3X4-MjrOfA - ottimo per cercare di ricreare il suono
- https://www.instructables.com/Arduino-Based-Lightsaber-With-Light-and-Sound-Effe/ - ho provato a capire l'implementazione del sorgente ma è complicatino da leggere oltre alcuni commenti in cirillico del main loop
- https://forum.arduino.cc/t/lightsaber-sound-synthesis/424537 - qui usano un prop shield, molto interessante considerando che è apposta per questo tipo di prop, ma non compatibili direttamente con esp32 (servirebbe qualche adapter board)
- https://www.reddit.com/r/arduino/comments/1863vjv/arduino_lightsaber_soundboard/ - una risposta a questo thread mi ha effettivamente aiutato a capire meglio il sorgente del secondo link
- https://en.wikipedia.org/wiki/Mains_hum - ah è *letteralmente* la frequenza della corrente di casa
- https://github.com/AlexGyver/EnglishProjects/tree/master/GyverSaber