# RMS Titanic · Huhtikuu 1912

Kävele Titanicin venekannelta ensimmäisen luokan pääportaikkoon, tutki hyttejä ja kurkista konehuoneeseen. Suomenkielinen 3D-kierros toimii ilman verkkoyhteyttä.

![Titanicin ulkokuva pelissä](kuvat/titanic.jpg)

## Lataa testiversio 0.4

| Laite | Tiedosto |
| --- | --- |
| Android | [Titanic-1912.apk](https://github.com/Haiko650/titanic/raw/refs/heads/main/lataus/Titanic-1912.apk) |
| Selain, myös Chromebook | [Titanic-1912-selain.zip](https://github.com/Haiko650/titanic/raw/refs/heads/main/lataus/Titanic-1912-selain.zip) |

**Android** · Jos asensit aiemman testiversion (0.1–0.3), poista vanha Titanic 1912 ennen asennusta. Tämän version testiallekirjoitus on vaihtunut. Avaa lataamasi APK ja valitse Asenna. Avaa sen jälkeen Titanic 1912. Odota, kunnes latauspalkki on täyttynyt ja laiva näkyy. Kyseessä on testiversio, jonka tunniste on `fi.haiko650.titanic1912`. Sovellus käyttää laitteen WebView-komponenttia. Se ei pyydä verkkoyhteyttä, sijaintia, tallennustilaa, kameraa eikä mikrofonia. Ohjeen lähdelinkit avautuvat erikseen selaimeen.

**Selain** · Pura ZIP ja avaa `Titanic-1912.html` Chromessa. Kaikki pelin tarvitsema sisältö on samassa tiedostossa. Repositorion [index.html](index.html) sisältää saman pelin. Tarvitset ajantasaisen selaimen ja WebGL 2 -tuen. Jos puhelimella näkyy pelkkää lähdekoodia, käytä ladattua tiedostoa tai APK-versiota.

## Uutta versiossa 0.4

| Portaikon ylätasanne päivällä | Sama näkymä illalla |
| --- | --- |
| ![Lasikatto ja kattokruunu](kuvat/ylatasanne.jpg) | ![Iltavalo portaikossa](kuvat/iltakupoli.jpg) |
| **A-kannen pääportaikko** | **D-kannen vastaanottosali** |
| ![Kello ja rautakaiteet](kuvat/portaikko.jpg) | ![Vastaanottosali](kuvat/vastaanottosali.jpg) |

- **Pääportaikko** · Lasikupolin lyijypuitteet ja koristeikkunat on uusittu. Kruunun lasiosat, kaiteiden metallikoristeet, käsijohteet ja kellon puuleikkaukset näkyvät lähietäisyydeltä.
- **Vastaanottosali** · D-kannella portaiden juurella on avonainen flyygeli, valkoiset koristepylväät, sohvia ja kuvioitu matto.
- **A-kansi** · Lasitetulla kävelykannella on puiset lepotuolit, ikkunakaiteet ja lamput. Salonkiin ja tupakkasaliin lisättiin koristekatot ja valaisimia. Tupakkasalin takassa palaa tuli.
- **Android** · Kuva jatkuu etukameran ympärille asti. Painikkeille ja kartalle jätetään tilaa kameran kohdalla.
- **Valaistus** · Ikkunoista ja lasikupolista tuleva valo muuttuu vuorokaudenajan mukaan. Messinki, lakattu puu, verhoilu ja lasi heijastavat valoa eri tavoin. Valaisimien vaikutus lasketaan käynnistyksessä kullekin kannelle kolmella korkeudella.

Graafisena vertailukohtana oli [Titanic: Honor and Glory](https://titanichg.com/). Tämän kierroksen 3D-mallit, materiaalit ja valaistus on rakennettu itsenäisesti. [Vertaa kahta peliversiota kuudessa eri tilassa](VERTAILU.md).

## Ensimmäinen kierros

1. Käännä puhelin vaakatasoon, jos haluat nähdä kerralla enemmän laivaa. Pyöritä ulkokuvaa vetämällä ja lähennä nipistämällä.
2. Valitse **Kävele**. Liiku vasemman peukalon ohjaimella. Käännä katsetta vetämällä oikealla peukalolla. Kahdella napautuksella kävelet hetken eteenpäin.
3. Valitse **Kansikartta**, sitten **A** ja **Pääportaikko**. Katso ylös kupoliin. Nouse leveitä keskiportaita, käänny välitasanteella sivulle ja nouse kapeampia portaita vastakkaiseen suuntaan.
4. Avaa **B → Keulakansi** ja kierrä ankkurinosturi. Valitse **B → Peräkansi** nähdäksesi telakointisillan. Kansien väliset ulkoportaat näet valitsemalla **C → Keulan kaivokansi**.
5. Avaa **D → Vastaanottosali**. Kierrä flyygeli ja kävele portaikosta poispäin ruokasaliin. Jatka kartan avulla **F**-kannen uima-altaalle. Avaa konehuoneet kartan **K**-painikkeella. **V** vie venekannen kohteisiin.

Yläreunan aurinkopainike vaihtaa valaistusta. Äänet saa käyttöön kaiutinpainikkeesta. Tietokoneella voit liikkua WASD- tai nuolinäppäimillä, kääntää katsetta hiirellä ja avata kartan M-näppäimellä. Android-sovelluksen paluutoiminto sulkee ensin valikon ja palauttaa sitten ulkokuvaan.

## Peli Androidilla

Nämä kolme kuvakaappausta ovat Android 14 -emulaattorista. Niissä näkyvät pelin omat kosketuspainikkeet.

| Ulkokuva | Venekansi | Pääportaikko |
| --- | --- | --- |
| ![Laiva ja alavalikko](kuvat/android-ulkokuva.png) | ![Venekansi ja kosketusohjain](kuvat/android-venekansi.png) | ![A-kannen pääportaikko Androidilla](kuvat/android-paaportaikko.png) |

## Kuvia kierrokselta

Kuvat on piirretty version 0.4 omalla 3D-mallilla ja varjostimilla ilman käyttöliittymää. Näytön tarkkuus ja laitteen grafiikkasuoritin vaikuttavat lopputulokseen.

| D-kannen flyygeli | Ensimmäisen luokan salonki |
| --- | --- |
| ![Flyygeli ja pääportaikko](kuvat/flyygeli.jpg) | ![Salongin kalustus](kuvat/salonki.jpg) |
| **Lasitettu kävelykansi** | **Pääportaat illalla** |
| ![Kansituoleja](kuvat/kavelykansi.jpg) | ![Pääportaikko iltavalaistuksessa](kuvat/porrasilta.jpg) |
| **Venekansi** | **Komentosilta** |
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

Mallissa on 1 054 019 kolmiota. Yhden kärkipisteen tiedot vievät 20 tavua entisen 28 tavun sijaan. Piirtovaiheessa kalusteet ja rakenteet käsitellään erikseen, jolloin näkökentän ulkopuolisia yksityiskohtia voidaan jättää pois.

Keskimäärin pääkuvan piirtoon lähetetyt kolmiot 40 näkymässä

| Kuvasuhde | Versio 0.3 | Versio 0.4 |
| --- | ---: | ---: |
| Vaaka (1,95) | 193 253 | 132 982 |
| Pysty (393 × 852) | 182 372 | 122 141 |

Otos sisältää ulkokuvan ja kunkin version omat 39 karttakohdetta. Myös kameran kuvakulma muuttui. Luvut kuvaavat pelkän pääkuvan geometriaa. Niistä ei voi päätellä puhelimen ruudunpäivitysnopeutta tai akun kulutusta.

- [Chrome-testi](https://github.com/Haiko650/titanic/actions/runs/50095563683) tarkistaa 39 aloituspistettä, 68 kulkua portaissa, kosketusohjauksen sekä painikkeiden ja kartan sijoittelun etukameran ympärille. Testi ottaa kuvakaappaukset koossa 393 × 852 ja 852 × 393. Aja paikallisesti komennolla `node tests/mobile.mjs`. Testi tarvitsee Node.js:n ja Chromen.
- Komento `node tests/routes.mjs` tarkistaa matkustajareittien jatkuvuuden 25 cm:n ruudukolla. Tarkistus käy läpi kulkualueet, seinät, esteet ja portaiden molemmat päät. Se tutkii erikseen avokansien kaiteita, porrasaukkojen sivuja, B-kannen kulkuaukkoja ja mallin koordinaatteja. Testi varmistaa myös, että tekstuurikoordinaatit mahtuvat käytössä olevaan 16 bitin esitysmuotoon.
- [Android-testi](https://github.com/Haiko650/titanic/actions/runs/50095563713) kokoaa sovelluksen ja tarkistaa APK:n allekirjoituksen sekä HTML-tiedoston vastaavuuden. Versio 0.4 asennettiin Android 14 -emulaattoriin. Testi tarkistaa aktiivisen sovelluksen, yläreunan kuvan ja valitun näkymän korostuksen kuvakaappauksista. Se siirtyy ulkokuvasta venekannelle, avaa kansikartan, vaihtaa A-kannelle ja avaa pääportaikon. Fyysistä puhelinta ei käytetty. Käännöskomento on `bash android/build.sh`. Se vaatii Linuxin tai vastaavan ympäristön, Android SDK:n, JDK:n, OpenSSL:n ja zip-työkalut. Aseta `ANDROID_HOME` SDK-hakemistoon.
- Latauskansion versio 0.4 käyttää kertakäyttöistä testiallekirjoitusta. Uudelleenkäännös saa eri allekirjoituksen, joten aiempi testiversio voi olla tarpeen poistaa ennen seuraavan asentamista. Älä käytä testiallekirjoitusta kauppajulkaisuun.
- [Ladattavien tiedostojen SHA-256-tarkisteet](lataus/SHA256SUMS.txt)

Pelin ja Android-koontityökalujen lähdekoodi on [tallennettu GitHubiin](https://github.com/Haiko650/titanic/tree/195b73fd1bcee9c77e9e8e2dea30feb1742b3a07). Latauskansion paketit ovat tämän testiversion kopiot. Uudet käännökset löytyvät [Actions-sivulta](https://github.com/Haiko650/titanic/actions).

