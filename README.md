# Progetto-Sistemi-Embedded: SPADA LASER

Repository per il progetto del corso di Sistemi Embedded 2024/2025

## Descrizione
Il progetto consiste in una spada laser con LED indirizzabili e generazione del suono dinamica tramite il protocollo I2S e dati di un giroscopio.
L'assemblaggio fisico ha preso ispirazione dal progetto di Mad Gyver: [fonte](https://www.instructables.com/Arduino-Based-Lightsaber-With-Light-and-Sound-Effe/).

## Materiali 
 - una ESP32 flashata con il codice sorgente in ./complete_version
 - uno speaker (consiglio almeno 3W) con amplificatore I2S-compatible (come un MAX98357A)
 - un giroscopio (come un MPU6050)
 - un pulsante
 - un tubo idraulico ad innesto da 40mm, 20-30cm per l'elsa
 - un tubo in plexiglass opaco da 40mm, 75cm per la "lama"
 - una striscia da 150cm di LED indirizzabili (60LED/m, 5V)
 - stuzzicadenti o bastoncini per tenere i LED al centro del tubo

Opzionali: morsetti ad innesto rapido (se non si vuole saldare cavi), cavi dupont da 40cm per comodità.


## Risultato
| ![](img/1000045170.jpg) | ![](img/1000045172.jpg) | ![](img/1000045173.jpg) |
|-------------------------|-------------------------|-------------------------|

## Possibili estensioni future
Il progetto può essere esteso in vari modi, alcuni spunti utili:
 - raffinare la correzione dell'audio in basi ai dati del giroscopio, magari con qualche tecnica PID;
 - rendere il progetto wireless introducendo delle batterie ricaricabili;
 - migliorare la riproduzione audio dividendo il carico di lavoro su 2 board che comunicano tra di loro;
 - puramente estetico: stampare in 3D un manico più estetico, magari anche apribile per mettere mano al circuito senza dover disassemblare tutto;