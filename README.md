# RMS Titanic · Huhtikuu 1912

Kävele Titanicin venekannelta ensimmäisen luokan pääportaikkoon, tutki hyttejä ja kurkista konehuoneeseen. Suomenkielinen 3D-kierros toimii ilman verkkoyhteyttä.

![Titanicin ulkokuva pelissä](kuvat/titanic062.jpg)

## Lataa testiversio 0.6.3

| Laite | Tiedosto |
| --- | --- |
| Android | [Titanic-1912.apk](https://github.com/Haiko650/titanic/raw/refs/heads/main/lataus/Titanic-1912.apk) |
| Selain, myös Chromebook | [Titanic-1912-selain.zip](https://github.com/Haiko650/titanic/raw/refs/heads/main/lataus/Titanic-1912-selain.zip) |

**Android** · Versiossa 0.6.3 on uusi testiallekirjoitus. Jos puhelimessa on Titanic 1912:n aiempi testiversio, se täytyy poistaa ennen tämän APK:n asennusta. Poistaminen tyhjentää vanhan sovelluksen paikalliset tiedot. Avaa lataamasi APK ja valitse Asenna. Avaa sen jälkeen Titanic 1912. Odota, kunnes latauspalkki on täyttynyt ja laiva näkyy. Kyseessä on testiversio, jonka tunniste on `fi.haiko650.titanic1912`. Sovellus käyttää laitteen WebView-komponenttia. Se ei pyydä verkkoyhteyttä, sijaintia, tallennustilaa, kameraa eikä mikrofonia. Ohjeen lähdelinkit avautuvat erikseen selaimeen.

**Selain** · Pura ZIP ja avaa `Titanic-1912.html` Chromessa. Kaikki pelin tarvitsema sisältö on samassa tiedostossa. Repositorion [index.html](index.html) sisältää saman pelin. Tarvitset ajantasaisen selaimen ja WebGL 2 -tuen. Jos puhelimella näkyy pelkkää lähdekoodia, käytä ladattua tiedostoa tai APK-versiota.

## Unreal Engine 5.7 · kehitysversio 0.7.1

[Rinnakkainen Unreal-projekti ja esikatselukuvat](Unreal/README.md) sisältävät muunnetun laivamallin, kosketusohjauksen ja Androidin suorituskykyasetukset. Unreal-version käännös ja puhelintestaus ovat vielä tekemättä. Yllä olevat lataukset sisältävät WebGL-version 0.6.3.

## Radioasema versiossa 0.6.3

Valitse **Kansikartta → V → Radiohuone**. Napauta **Kuuntele MGY**. Äänet kytkeytyvät päälle, ja kirjain kerrallaan syttyvä merkki seuraa Titanicin kutsutunnusta. Ääninäyte kestää 3,5 sekuntia. Voit keskeyttää sen samasta painikkeesta. Kaiutinpainikkeesta saat myös meren ja koneiston äänet pois.

![Sähköttäjän pöytä, kuulokkeet, sähkötysavaimet ja magneettinen ilmaisin](kuvat/radiohuone063.jpg)

Katso kohti työpöytää ja peruuta pari askelta. Vasemmanpuoleisesta ovesta pääset lähetinhuoneeseen ja oikeanpuoleisesta sähköttäjien hyttiin. Molempiin pääsee myös suoraan venekannen kohdeluettelon lopusta.

| Lähetinhuone | Sähköttäjien hytti |
| --- | --- |
| ![Moottori, generaattori ja kuparikela](kuvat/lahetinhuone063.jpg) | ![Kerrossänky, tikkaat ja pesupöytä](kuvat/sahkottajien-hytti063.jpg) |

Kolmen huoneen keskinäinen sijainti perustuu tutkimuskirjallisuuteen. [Lue, mitkä yksityiskohdat ovat tulkintoja](LAHTEET.md#radioasema-versiossa-063).

## Uutta versiossa 0.6.2

**Kansikartta → V** avaa venekannen. Ruorihuone ja siltasiipi löytyvät venekannen kohdeluettelosta.

- **Ruorihuone** vie toisen ruorin taakse. Kulje jommastakummasta sivuovesta eteenpäin, niin pääset varsinaiselle komentosillalle.
- **Siltasiipi · paapuuri** vie vasemmalle siivelle. Katso keulaan päin nähdäksesi suuntimalaitteen. Jatka pelastusrenkaan ohi tähystyshyttiin ja käänny katsomaan pitkin laivan kylkeä.
- **Komentosilta** vie etummaisen ruorin taakse. Katso kompassin yli kohti ikkunoita. Näet peräsinkulman osoittimen, suuntakortin ja vesitiiviiden ovien merkkitaulun.

| Kompassi ja peräsinkulman osoitin | Paapuurin siltasiipi |
| --- | --- |
| ![Kompassiruusu ja ikkunapilarin laitteet](kuvat/kompassi062.jpg) | ![Pelastusrengas ja tähystyshytti](kuvat/siltasiipi062.jpg) |
| **Suuntimalaite ja keula** | **Ulkokameran näkymä** |
| ![Keula suuntimalaitteen takaa](kuvat/suuntimalaite062.jpg) | ![Komentosilta keulamaston suunnasta](kuvat/silta-ulkoa062.jpg) |

Laitteiden lukemat ovat esimerkkejä. [Lue lähteistä ja yksityiskohtien tarkkuudesta](LAHTEET.md#komentosillan-laitteet-versiossa-062).

## Komentosilta ennen ja nyt

Valitse **Kansikartta → V → Komentosilta ulkoa**. Vedä näkymää sivulle nähdäksesi, kuinka komentosillan siivet ulottuvat laivan laitojen yli. **Ulkokuva** palauttaa koko laivan näkyviin.

| 0.6 | 0.6.2 samasta kuvakulmasta |
| --- | --- |
| ![Vanhan mallin yhtenäinen ikkunarivi](kuvat/silta-ennen.jpg) | ![Uusi yhdeksän ikkunan keskiosa, avoimet siivet ja tähystyshytit](kuvat/silta062.jpg) |
| **Komentosilta** | **Ruorihuone** |
| ![Ruori ja käskynvälittimet](kuvat/komentosilta062.jpg) | ![Näkymä ruorihuoneesta eteenpäin](kuvat/ruorihuone062.jpg) |

**Kansikartta → V → Komentosilta** vie suoraan ruorin viereen. Kulje jommallekummalle siivelle ja katso tähystyshytistä pitkin laivan kylkeä. Palaa keskiosaa kohti. Perän puolella sivuovista pääsee ruorihuoneeseen, jossa on toinen ruori.

![Paapuurin tähystyshytti ja punainen kulkuvalo](kuvat/siltasiipi061.jpg)

Versiosta 0.6.1 alkaen komentosillan keskellä on yhdeksän etuikkunaa, kello ja viisi käskynvälitintä. Ruorihuoneen suorassa etuseinässä on viisi ikkunaa. Myös alempien kansien etuseiniä, lasitusta, lastinostureita ja perän telakointisiltaa muutettiin. Kahdeksasta lastinosturista kaksi on keulassa ja kuusi perässä. [Tutustu valokuviin, piirustuksiin ja arvioituihin yksityiskohtiin](LAHTEET.md#komentosilta-ja-lastinosturit-versiossa-061).

## Uutta versiossa 0.6

Valitse **Kansikartta → A → Pääportaikko**. Katso portaiden alapäästä kohti kelloa ja vaihda valaistusta aurinkopainikkeella. Nouse sitten kellon luokse. Kun liikut sivulle, näet veistosten syvyyden ja lakatun puun heijastusten liikkeen.

![A-kannen pääportaikko päivänvalossa](kuvat/portaikko06.jpg)

| Kellon puuleikkaukset | Kaiteen pronssivalaisin |
| --- | --- |
| ![Kellon hahmot ja seppele](kuvat/kello06.jpg) | ![Valaisinta kannatteleva siivekäs hahmo](kuvat/valaisin06.jpg) |
| **Lasikupoli ylätasanteelta** | **Portaikko illalla** |
| ![Lasikupoli ja kaiteet](kuvat/kupoli06.jpg) | ![A-kannen portaikko illalla](kuvat/iltavalo06.jpg) |
| **Keula ja ankkuri** | **Runkolevyjen saumat** |
| ![Keulan nimikirjaimet](kuvat/keula06.jpg) | ![Niittirivejä ikkunoiden ympärillä](kuvat/levytys06.jpg) |
| **Venekannen lankutus** | **Tupakkasalin puupaneelit** |
| ![Venekansi](kuvat/kansi06.jpg) | ![Tupakkasali](kuvat/tupakkasali06.jpg) |

- **Pääportaikko** · Kellotaulua kehystävät kaksi puuhahmoa ja lehväseppele. Uuden keskikaiteen alapäässä seisoo soihtua kannatteleva pronssihahmo. Nouse portaat kummalta puolelta tahansa. Kupolista tuleva valo piirtää kaiteiden ja veistoksen varjot askelmille.
- **Puupinnat** · Kannen lankut, porrastasot, tamminen panelointi ja listat saivat pintaan syyt ja pienet korkeuserot, jotka muuttavat heijastuksia katselukulman mukaan.
- **Rungon lähikuvat** · Teräslevyjen saumat ja niittirivit erottuvat parhaiten kyljen vaaleassa osassa. Ulkokuvaa voi suurentaa 22-kertaiseksi. Siirrä suurennettua näkymää kahdella sormella keulasta perään. Kaksoisnapautus palauttaa koko laivan kuvaan.

[Vertaa kuutta näkymää edelliseen versioon](VERTAILU.md). Kuvat on piirretty pelin omilla 3D-malleilla ja varjostimilla ilman käyttöliittymää. [Titanic: Honor and Gloryn Project 401](https://titanichg.com/project-401) on valaistuksen, materiaalien ja yksityiskohtien visuaalinen vertailukohta. [Lue historiallisista lähteistä ja tehdyistä tulkinnoista](LAHTEET.md).

## Kahvilat ja hytit versiossa 0.5

Avaa **Kansikartta → B → Café Parisien**. Kävele ikkunapöytien vieritse ja vaihda valaistusta aurinkopainikkeella. Siirry sen jälkeen kohtaan **C → Ensimmäisen luokan hytti**. Käännä katsetta pesupöydän puoleen ja liiku peilin edessä sivusuunnassa.

| Ikkunapöydät Café Parisienissa | Kahden hengen hytti |
| --- | --- |
| ![Café Parisien](kuvat/parisien.jpg) | ![Ensimmäisen luokan hytti](kuvat/hytti1.jpg) |
| **Verantakahvila A-kannella** | **Pesupöytä C-kannella** |
| ![Verantakahvila](kuvat/veranta.jpg) | ![Pesupöytä ja seinäpeili](kuvat/pesupoyta.jpg) |
| **Café Parisien iltavalossa** | **Hytti illalla** |
| ![Kahvila illalla](kuvat/iltakahvi.jpg) | ![Sisävalot hytissä](kuvat/hyttiilta.jpg) |

- **Café Parisien** · Säleikkökaaret, köynnökset ja kuusi ikkunapöytää reunustavat pitkää käytävää. Ikkunoista näkyy meri. Pöydillä on kahviastioita ja pieniä kukkamaljakoita.
- **Verantakahvila** · Korituolien selkänojat kaareutuvat istuimen ympärille. Katon poikkipalkkien väleissä on vaaleat säleiköt.
- **Ensimmäisen luokan hytit** · Kaksi vastakkaisilla laidoilla sijaitsevaa C-kannen hyttiä on kalustettu muita tarkemmin. Vuoteissa on puiset päädyt, messinkikoristeet ja tikatut peitteet. Hytissä on sohva ja pesupöytä. Peilissä näkyy huone oikeasta katselukulmasta.
- **Toisen luokan kirjasto** · Kattopaneelit jatkuvat nyt lukunurkkaukseen asti.

[Katso kolmen tilan muutokset rinnakkain](VERTAILU.md). Kuvasarjat on piirretty itse pelistä.

## Portaikko ja vastaanottosali versiossa 0.4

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

Graafisena vertailukohtana oli [Titanic: Honor and Glory](https://titanichg.com/). Tämän kierroksen 3D-mallit, materiaalit ja valaistus on rakennettu itsenäisesti. [Vertaa aiempien versioiden kuutta näkymää](VERTAILU.md#versiot-03-ja-04).

## Ensimmäinen kierros

1. Käännä puhelin vaakatasoon, jos haluat nähdä kerralla enemmän laivaa. Pyöritä ulkokuvaa yhdellä sormella ja lähennä levittämällä kahta sormea. Kaksoisnapautus lähentää valittuun kohtaan tai palauttaa yleiskuvan.
2. Valitse **Kävele**. Liiku vasemman peukalon ohjaimella. Käännä katsetta vetämällä oikealla peukalolla. Kahdella napautuksella kävelet hetken eteenpäin.
3. Valitse **Kansikartta**, sitten **A** ja **Pääportaikko**. Katso ylös kupoliin. Nouse keskikaiteen jompaakumpaa puolta kellon luo. Käänny välitasanteella sivulle ja jatka reunaportaita vastakkaiseen suuntaan.
4. Avaa **B → Keulakansi** ja kierrä ankkurinosturi. Valitse **B → Peräkansi** nähdäksesi telakointisillan. Kansien väliset ulkoportaat näet valitsemalla **C → Keulan kaivokansi**.
5. Avaa **D → Vastaanottosali**. Kierrä flyygeli ja kävele portaikosta poispäin ruokasaliin. Jatka kartan avulla **F**-kannen uima-altaalle. Avaa konehuoneet kartan **K**-painikkeella. **V** vie venekannen kohteisiin.

Yläreunan aurinkopainike vaihtaa valaistusta. Äänet saa käyttöön kaiutinpainikkeesta. Tietokoneella voit liikkua WASD- tai nuolinäppäimillä, kääntää katsetta hiirellä ja avata kartan M-näppäimellä. Ulkokuvassa hiiren rulla lähentää osoittimen kohdalle. Pidä Shift pohjassa ja vedä hiirellä siirtääksesi suurennettua näkymää. Android-sovelluksen paluutoiminto sulkee ensin valikon ja palauttaa sitten ulkokuvaan.

## Peli Androidilla

[Versio 0.6.3 testattiin Android 14 -emulaattorissa](https://github.com/Haiko650/titanic/actions/runs/50507197983). Alla olevat kolme kuvaa ovat aiemman version 0.6 emulaattoritestistä. Emulaattorin näyttö oli 480 × 960 pikseliä. Kuvat sisältävät kosketuspainikkeet. Fyysisen puhelimen suorituskykyä ei mitattu.

| Ulkokuva | Venekansi | Pääportaikko |
| --- | --- | --- |
| ![Laiva ja alavalikko](kuvat/android-laiva06.png) | ![Venekansi ja kosketusohjain](kuvat/android-kansi06.png) | ![A-kannen pääportaikko Androidilla](kuvat/android-portaat06.png) |

## Kuvia kierrokselta

Kuvat on piirretty pelin omalla 3D-mallilla ja varjostimilla ilman käyttöliittymää. Ensimmäiset neljä kuvaa ovat versiosta 0.5 ja muut versiosta 0.4. Näytön tarkkuus ja laitteen grafiikkasuoritin vaikuttavat lopputulokseen.

| Ikkunapöytä | Hytin peili |
| --- | --- |
| ![Kahvipöytä](kuvat/poyta.jpg) | ![Peilin heijastus](kuvat/peili.jpg) |
| **Toisen luokan kirjasto** | **Verantakahvila** |
| ![Kirjasto](kuvat/kirjasto.jpg) | ![Verantakahvilan istuimet](kuvat/veranta.jpg) |
| **D-kannen flyygeli** | **Ensimmäisen luokan salonki** |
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

Kierroksella on 43 kävelykohdetta ja erillinen komentosillan ulkonäkymä. Venekannelta pääsee jalan A–G-kansien kohteisiin. Koneistot ovat erillisiä kävelyalueita. Kartta esittää mallia. Sen perusteella ei voi päätellä esimerkiksi kaikkia alkuperäisiä hyttinumeroita, laipioita tai luokkarajoja.

Aikakauden piirustukset, vuoden 1912 tutkintakertomus ja sisarlaiva Olympicin valokuvat auttoivat tilojen sijoittelussa ja ilmeen suunnittelussa. Sisustukset ja kalustus ovat tulkintoja. Kaikkia huoneita, koneita ja rakenteita ei ole jäljennetty. [Lue lähteet ja mallinnuksen rajaukset](LAHTEET.md).

<img src="kuvat/paaportaikko.jpg" width="300" alt="Pääportaikon lasikupoli ja kello pelin pystynäkymässä">

## Tekniikka ja testit

Peli rakentaa 3D-geometrian, pintakuviot ja äänet ohjelmallisesti. Piirto käyttää WebGL 2 -rajapintaa. Android-sovellus sisältää saman HTML-tiedoston paikallisena resurssina. Pelissä ei ole ulkoisia kirjastoja, ladattavia mallipaketteja, seurantaa tai kirjautumista.

Mallissa on 1 145 806 kolmiota. Varjot lasketaan erillisellä kevyemmällä ohjelmalla. Käynnistyksessä peli odottaa kunkin varjokartan ja peilikuvan valmistumista ennen seuraavan näkymän piirtämistä. Jos ensimmäisen heijastuksen laskenta kestää kevyessä grafiikkatilassa yli 1,4 sekuntia, peli pienentää aloituskuvan piirtoresoluutiota. Portaikon varjokartta lasketaan käynnistyksessä. Sen tarkkuus on laitteesta riippuen 512 × 512 tai 1 024 × 1 024. Rungon pintakuvio tuotetaan ohjelmallisesti, joten niittejä ei tarvitse piirtää yksittäisinä kappaleina. Yhden kärkipisteen tiedot vievät 20 tavua entisen 28 tavun sijaan. Piirtovaiheessa kalusteet ja rakenteet käsitellään erikseen, jolloin näkökentän ulkopuolisia yksityiskohtia voidaan jättää pois.

Taulukossa näkyy pääkuvan keskimääräinen kolmiomäärä eri versioissa.

| Kuvasuhde | Versio 0.3 | Versio 0.4 | Versio 0.5 | Versio 0.6 | Versio 0.6.1 | Versio 0.6.2 | Versio 0.6.3 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Vaaka (1,95) | 193 253 | 132 982 | 134 245 | 138 891 | 143 737 | 141 129 | 138 683 |
| Pysty (393 × 852) | 182 372 | 122 141 | 122 986 | 126 733 | 132 214 | 129 852 | 129 169 |

Otos sisältää ulkokuvan ja kunkin version kaikki kävelykohteet. Versiossa 0.6.3 näkymiä oli 44, versiossa 0.6.2 niitä oli 42 ja aiemmissa 40. Uudet sisänäkymät ja kameroiden kuvakulmat vaikuttavat keskiarvoon. Luvut kuvaavat pelkän pääkuvan geometriaa. Hytin peilin piirtäminen on erillinen työvaihe. Peli käyttää siihen samaa muistialuetta kuin laivan heijastukseen ulkokuvassa. Pelkkä katseen kääntäminen ei edellytä uutta peilikuvaa. Kolmiomääristä ei voi päätellä puhelimen ruudunpäivitysnopeutta tai akun kulutusta.

- [Chrome-testi](https://github.com/Haiko650/titanic/actions/runs/50507197914) tarkistaa 43 aloituspistettä, 68 kulkua portaissa, kosketusohjauksen sekä painikkeiden ja kartan sijoittelun etukameran ympärille. Testi tarkistaa myös MGY-merkkien ajoituksen ja äänen katkeamisen karttaa avattaessa. Se varmistaa, että peilikuva päivittyy paikan vaihtuessa ja että lähikuvan kohde pysyy kahden sormen välissä zoomauksen ja siirron aikana. Se ottaa kuvakaappaukset koossa 393 × 852 ja 852 × 393. Aja paikallisesti komennolla `node tests/mobile.mjs`. Testi tarvitsee Node.js:n ja Chromen.
- Komento `node tests/routes.mjs` tarkistaa matkustajareittien jatkuvuuden 25 cm:n ruudukolla. Testi kulkee komentosillalta paapuurin käytävää pitkin radioasemalle ja molempiin sivuhuoneisiin. Tarkistus käy läpi kulkualueet, seinät, esteet ja portaiden molemmat päät. Se tutkii erikseen avokansien kaiteita, porrasaukkojen sivuja, B-kannen kulkuaukkoja ja mallin koordinaatteja. Testi tarkistaa tekstuurikoordinaatit sekä kävelyn kahviloiden käytävillä ja kahden hengen hyteissä. Se varmistaa myös kulun A-kannen keskikaiteen kummaltakin puolelta. Uuden kaiteen, valaisinpylvään, pesupöytien ja ikkunapöydän kohdalla pelaajan on pysähdyttävä.
- [Android-testi](https://github.com/Haiko650/titanic/actions/runs/50507197983) kokoaa sovelluksen ja tarkistaa APK:n allekirjoituksen sekä HTML-tiedoston vastaavuuden. Versio 0.6.3 asennettiin Android 14 -emulaattoriin. Testi tarkistaa aktiivisen sovelluksen, yläreunan kuvan ja valitun näkymän korostuksen kuvakaappauksista. Se siirtyy ulkokuvasta venekannelle, avaa kartalta komentosillan ulko- ja sisänäkymät, käy radiohuoneessa ja siirtyy A-kannen pääportaikkoon. Fyysistä puhelinta ei käytetty. Käännöskomento on `bash android/build.sh`. Se vaatii Linuxin tai vastaavan ympäristön, Android SDK:n, JDK:n, OpenSSL:n ja zip-työkalut. Aseta `ANDROID_HOME` SDK-hakemistoon.
- Latauskansion versio 0.6.3 käyttää kertakäyttöistä testiallekirjoitusta. Uudelleenkäännös saa eri allekirjoituksen, joten aiempi testiversio voi olla tarpeen poistaa ennen seuraavan asentamista. Älä käytä testiallekirjoitusta kauppajulkaisuun.
- [Ladattavien tiedostojen SHA-256-tarkisteet](lataus/SHA256SUMS.txt)

Pelin ja Android-koontityökalujen lähdekoodi on [tallennettu GitHubiin](https://github.com/Haiko650/titanic/tree/da92c0e8d4c11b5f6e06b532e070c5a634222b1b). Päähaaran Chrome-työnkulku vertaa molempien latauspakettien sisältämää peliä suoraan päähaaran index.html-tiedostoon. Uudet käännökset löytyvät [Actions-sivulta](https://github.com/Haiko650/titanic/actions).
