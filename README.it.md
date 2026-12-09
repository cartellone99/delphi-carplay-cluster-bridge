# Delphi CarPlay Cluster Bridge

## v1.0-rc.1 — candidato sperimentale, solo sorgenti

**Non è una versione installabile né validata sulla radio.** Questa revisione riguarda le indicazioni RGI: frecce, distanza, strada e corsie. La mappa nel cockpit è rimandata.

Il profilo RGI indipendente comprende un mittente iAP2 autonomo, un lettore HMI separato e il salvataggio della scelta ON/OFF. Parte spento. **La voce visibile nelle impostazioni MIB / App-Connect non è ancora collegata alla schermata e all'evento HMI.**

Sono corretti i problemi riprodotti su destinatari multipli, corsie raggruppate, testo UTF-8 lungo, riconnessioni e indicazioni scadute. Il profilo HMI separato è stato compilato contro le classi ricostruite dal firmware locale P0879D. Queste prove non equivalgono a un test di funzionamento su QNX, iPhone e quadro strumenti.

### Test sul computer

Con Node 22 o successivo:

```sh
npm test
cmake -S native/rgi -B build/rgi
cmake --build build/rgi
ctest --test-dir build/rgi --output-on-failure
```

Il progetto CMake comprende sette programmi di test RGI. Altri controlli riproducibili sono descritti in [test/offline-rgi](test/offline-rgi/README.md).

### Stato della distribuzione

Prima di un rilascio operativo servono il menu MIB visibile, la build ARM/QNX verificata, l'integrazione del lancio del nuovo processo e prove al banco con messaggi reali dell'iPhone, inclusi on/off, riconnessioni, errori e ripristino.

Le cartelle e gli strumenti legacy relativi a installer/video sono conservati come riferimento upstream. **Non supportano questo profilo RGI-only e non costituiscono una procedura d'installazione.** Non utilizzare il vecchio installer per questo candidato.

Lo ZIP non contiene firmware, classi proprietarie, chiavi o binari da caricare sulla radio. Attribuzioni e licenze MIT sono conservate in [NOTICE](NOTICE) e [LICENSE](LICENSE).

[Note di rilascio](RELEASE_NOTES.md) · [Profilo e limiti](docs/RGI_ONLY.md) · [Risultati verificati](docs/validation/summary.json)
