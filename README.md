# RMS Titanic · Huhtikuu 1912

Kävele Titanicin venekannelta ensimmäisen luokan pääportaikkoon, tutki hyttejä ja kurkista konehuoneeseen. Suomenkielinen 3D-kierros toimii ilman verkkoyhteyttä.

![Titanicin ulkokuva pelissä](kuvat/titanic.jpg)

## Lataa testiversio 0.3

| Laite | Tiedosto |
| --- | --- |
| Android | [Titanic-1912.apk](https://github.com/Haiko650/titanic/raw/refs/heads/main/lataus/Titanic-1912.apk) |
| Selain, myös Chromebook | [Titanic-1912-selain.zip](https://github.com/Haiko650/titanic/raw/refs/heads/main/lataus/Titanic-1912-selain.zip) |

**Android** · Jos asensit version 0.1 tai 0.2, poista vanha Titanic 1912 ennen asennusta. Tämän version testiallekirjoitus on vaihtunut. Avaa lataamasi APK ja valitse Asenna. Avaa sen jälkeen Titanic 1912. Odota, kunnes latauspalkki on täyttynyt ja laiva näkyy. Kyseessä on testiversio, jonka tunniste on `fi.haiko650.titanic1912`. Sovellus käyttää laitteen WebView-komponenttia. Se ei pyydä verkkoyhteyttä, sijaintia, tallennustilaa, kameraa eikä mikrofonia. Ohjeen lähdelinkit avautuvat erikseen selaimeen.

**Selain** · Pura ZIP ja avaa `Titanic-1912.html` Chromessa. Kaikki pelin tarvitsema sisältö on samassa tiedostossa. Repositorion [index.html](index.html) sisältää saman pelin. Tarvitset ajantasaisen selaimen ja WebGL 2 -tuen. Jos puhelimella näkyy pelkkää lähdekoodia, käytä ladattua tiedostoa tai APK-versiota.

## Mitä 0.3:ssa muuttui

- Venekannella, A-kannen avoimella osuudella, keula- ja peräkansilla sekä kaivokansien ympärillä on nyt tolpat, vaakajohteet ja puiset käsijohteet. Porrasaukkojen reunat seuraavat portaiden leveyttä.
- Keulassa näkyvät nyt keskiankkurin nosturi, ankkuripesä ja ketjujen varusteet. Pelastusveneisiin lisättiin sidotut kangaspeitteet.
- Puu, metalli ja lasi reagoivat valoon eri tavoin. Uusi valaistus näyttää varjot esineiden alla ja säilyttää kirkkaiden pintojen sävyjä. Merellä näkyy liikkuva aallokko, vaahtoa ja kolmen piipun savua.
- Uimalassa on uudet käsijohteet, kattorakenteet ja portaat. Ensimmäisen luokan kattauksissa näkyvät laskostetut pöytäliinat, reunakoristellut lautaset, aterimet ja lasit.

Vertaile kuvia [aiempaan versioon 0.2](https://github.com/Haiko650/titanic/tree/11a8c3e32b4b7001c62c37013b199b80a4512a94).

## Ensimmäinen kierros

1. Käännä puhelin vaakatasoon, jos haluat nähdä kerralla enemmän laivaa. Pyöritä ulkokuvaa vetämällä ja lähennä nipistämällä.
2. Valitse **Kävele**. Liiku vasemman peukalon ohjaimella. Käännä katsetta vetämällä oikealla peukalolla. Kahdella napautuksella kävelet hetken eteenpäin.
3. Valitse **Kansikartta**, sitten **A** ja **Pääportaikko**. Katso ylös kupoliin. Nouse leveitä keskiportaita, käänny välitasanteella sivulle ja nouse kapeampia portaita vastakkaiseen suuntaan.
4. Avaa **B → Keulakansi** ja kierrä ankkurinosturi. Valitse **B → Peräkansi** nähdäksesi telakointisillan. Kansien väliset ulkoportaat näet valitsemalla **C → Keulan kaivokansi**.
5. Jatka **D**-kannen ensimmäisen luokan ruokasaliin ja **F**-kannen uima-altaalle. Avaa konehuoneet kartan **K**-painikkeella. **V** vie venekannen kohteisiin.

Yläreunan aurinkopainike vaihtaa valaistusta. Äänet saa käyttöön kaiutinpainikkeesta. Tietokoneella voit liikkua WASD- tai nuolinäppäimillä, kääntää katsetta hiirellä ja avata kartan M-näppäimellä. Android-sovelluksen paluutoiminto sulkee ensin valikon ja palauttaa sitten ulkokuvaan.

## Kuvia kierrokselta

Kuvat on piirretty version 0.3 omalla 3D-mallilla ja varjostimilla ilman käyttöliittymää. Näytön tarkkuus ja laitteen grafiikkasuoritin vaikuttavat lopputulokseen.

| Venekansi | Komentosilta |
| --- | --- |
| ![Venekannen näkymä](kuvat/venekansi.jpg) | ![Komentosillan ruori](kuvat/komentosilta.jpg) |
| **Keula ja ankkurinosturi** | **Perä ja telakointisilta** |
| ![Keula](kuvat/keula.jpg) | ![Peräkansi](kuvat/perakansi.jpg) |
| **Venekannen porrasaukko** | **Alas keulan kaivokannelle** |
| ![Porrasaukon kaiteet](kuvat/kaiteet.jpg) | ![Kaivokannen portaat](kuvat/kaivokansi.jpg) |
| **Ensimmäisen luokan ruokasali** | **Tupakkasali** |
| ![Ruokasali](kuvat/ruokasali.jpg) | ![Tupakkasali](kuvat/tupakkasali.jpg) |
| **Uimala** | **Voimistelusali** |
| ![Uimala](kuvat/uimala.jpg) | ![Voimistelusali](kuvat/voimistelusali.jpg) |
| **Kolmannen luokan hytti** | **Kolmannen luokan oleskelusali** |
| ![Kerrossänky](kuvat/hytti.jpg) | ![Oleskelusali](kuvat/oleskelusali.jpg) |

![Iltavalo merellä](kuvat/iltavalo.jpg)

## Mallin rajat

Kierroksella on 39 karttakohdetta. Venekannelta pääsee jalan A–G-kansien kohteisiin. Koneistot ovat erillisiä kävelyalueita. Kartta esittää mallia. Sen perusteella ei voi päätellä esimerkiksi kaikkia alkuperäisiä hyttinumeroita, laipioita tai luokkarajoja.

Aikakauden piirustukset, vuoden 1912 tutkintakertomus ja sisarlaiva Olympicin valokuvat auttoivat tilojen sijoittelussa ja ilmeen suunnittelussa. Sisustukset ja kalustus ovat tulkintoja. Kaikkia huoneita, koneita ja rakenteita ei ole jäljennetty. [Lue lähteet ja mallinnuksen rajaukset](LAHTEET.md).

<img src="kuvat/paaportaikko.jpg" width="300" alt="Pääportaikon lasikupoli ja kello pelin pystynäkymässä">

## Tekniikka ja testit

Peli rakentaa 3D-geometrian, pintakuviot ja äänet ohjelmallisesti. Piirto käyttää WebGL 2 -rajapintaa. Android-sovellus sisältää saman HTML-tiedoston paikallisena resurssina. Pelissä ei ole ulkoisia kirjastoja, ladattavia mallipaketteja, seurantaa tai kirjautumista.

- [Chrome-testi](https://github.com/Haiko650/titanic/actions/runs/50083266890) tarkistaa 39 aloituspistettä, 68 kulkua portaissa ja kosketusohjauksen. Testi ottaa kuvakaappaukset koossa 393 × 852 ja 852 × 393. Aja paikallisesti komennolla `node tests/mobile.mjs`. Testi tarvitsee Node.js:n ja Chromen.
- Komento `node tests/routes.mjs` tarkistaa matkustajareittien jatkuvuuden 25 cm:n ruudukolla. Tarkistus käy läpi kulkualueet, seinät, esteet ja portaiden molemmat päät. Se tutkii erikseen avokansien kaiteita, porrasaukkojen sivuja, B-kannen kulkuaukkoja ja mallin koordinaatteja.
- [Android-testi](https://github.com/Haiko650/titanic/actions/runs/50084502332) kokoaa sovelluksen ja tarkistaa APK:n allekirjoituksen sekä HTML-tiedoston vastaavuuden. Versio 0.3 asennettiin Android 14 -emulaattoriin. Testi tarkistaa aktiivisen sovelluksen ja korostetun valinnan kuvista. Se siirtyy ulkokuvasta venekannelle, avaa kansikartan, vaihtaa A-kannelle ja avaa pääportaikon. Fyysistä puhelinta ei käytetty. Käännöskomento on `bash android/build.sh`. Se vaatii Linuxin tai vastaavan ympäristön, Android SDK:n, JDK:n, OpenSSL:n ja zip-työkalut. Aseta `ANDROID_HOME` SDK-hakemistoon.
- Latauskansion versio 0.3 käyttää kertakäyttöistä testiallekirjoitusta. Uudelleenkäännös saa eri allekirjoituksen, joten aiempi testiversio voi olla tarpeen poistaa ennen seuraavan asentamista. Älä käytä testiallekirjoitusta kauppajulkaisuun.
- [Ladattavien tiedostojen SHA-256-tarkisteet](lataus/SHA256SUMS.txt)

Pelin ja Android-koontityökalujen lähdekoodi on [tallennettu GitHubiin](https://github.com/Haiko650/titanic/tree/95aeb89dea89b9c2745a647959f03ecd89dc2456). Latauskansion paketit ovat tämän testiversion kopiot. Uudet käännökset löytyvät [Actions-sivulta](https://github.com/Haiko650/titanic/actions).

