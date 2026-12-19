# RMS Titanic 1912 · Unreal Engine 5.7 Androidille

**Kehitysversio 0.7.0** sisältää C++-projektin, laivamallin muuntimen ja Androidin koontiskriptin. Unreal Editorin käännös, sovelluksen pakkaaminen ja laitetestaus ovat vielä tekemättä. Pelattava [Android- ja selainversio 0.6.2](../README.md#lataa-testiversio-062) säilyy omana julkaisunaan.

## Millainen laiva on

Kuvissa näkyy muunnettu geometria, jonka erillinen testiohjelma piirsi pelin HLSL-materiaalien avulla. Kuvat eivät ole Unrealissa tai puhelimessa otettuja kuvakaappauksia. Esimerkiksi pintojen pakkaus, reunojen pehmennys ja värisävyt voivat vielä muuttua.

![Venekannen lankutus ja kaide](Preview/venekansi.jpg)

| Pääportaikko päivällä | Pääportaikko illalla |
| --- | --- |
| ![Pääportaikko, päivä](Preview/portaikko.jpg) | ![Pääportaikko, ilta](Preview/iltavalo.jpg) |
| **Café Parisien** | **Ensimmäisen luokan ruokasali** |
| ![Kahvila](Preview/kahvila.jpg) | ![Ruokasali](Preview/ruokasali.jpg) |

![Ulkokuva vesirajasta ylöspäin](Preview/laiva.jpg)

| Komentosilta keulasta päin | Ruorin vieressä |
| --- | --- |
| ![Siivet ja keskimmäiset ikkunat](Preview/silta-ulkoa.jpg) | ![Komentosilta ja käskynvälittimet](Preview/komentosilta.jpg) |
| **Paapuurin siltasiipi** | **Ruorihuone** |
| ![Avoin siipi ja tähystyshytti](Preview/siltasiipi.jpg) | ![Näkymä toisen ruorin takaa](Preview/ruorihuone.jpg) |

Muunnin käyttää version 0.6.2 omaa laivamallia, huoneita, materiaaleja ja kulkureittejä. Myös [historialliset lähteet ja mallin rajaukset](../LAHTEET.md) ovat samat. Kolmeen koneistotilaan siirrytään kansikartasta. Kaikkia alkuperäisen laivan tiloja ei ole mallinnettu.

## Käyttöliittymä

- **Ulkokuva** avaa yleisnäkymän. Vedä yhdellä sormella tai lähennä ja siirrä kahdella.
- **Kävele** vie ensimmäisellä kerralla venekannelle. Liiku vasemman alakulman ohjaimella. Käännä katsetta oikealla ja kaksoisnapauta lyhyttä kävelyä varten.
- **Kansikartta** sisältää yhdeksän tasoa ja 41 kävelykohdetta. Valitse **V → Komentosilta** tai erillinen näkymä **V → Komentosilta ulkoa**. Venekannelta voit valita myös ruorihuoneen ja paapuurin siltasiiven.
- **Ilta ja Päivä** vaihtavat valaistusta. **Ääni** käynnistää meri- ja koneäänet. **FPS** näyttää ruutunopeuden sekä valittujen malliosien ja kolmioiden määrän.
- Androidin paluupainike sulkee kartan, palaa ulkokuvaan ja lopuksi poistuu pelistä. Tietokoneella toimintoja voi kokeilla hiirellä, näppäimillä WASD, M, L ja Esc.

## Mitä puhelin piirtää

Tavoite on tasainen 30 kuvaa sekunnissa eli noin 33 ms kuvaa kohti. Tavoitetta ei ole vielä mitattu puhelimella. Peli käyttää vaakasuuntaa, mobiilin kevyttä piirtoa ja rajattua sisäistä tarkkuutta. Taivas, vesi ja pinnat eivät tarvitse reaaliaikaista varjokarttaa tai erillistä heijastuskameraa.

Laiva on jaettu 515 osaan. Taivas ja meri lisäävät kaksi. 424 osalla on toinen, kevyempi tarkkuustaso. Kaksi valaistustilaa lasketaan etukäteen, ja laskennassa käytetään 840 valaisimen tietoja. Mallissa on 1 138 359 kolmiota täydellä ja 676 153 pienimmällä tarkkuudella. Muunnin ohittaa 72 pinta-alatonta kolmiota.

Sovellus valitsee näytettävät osat sijainnin, kansien ja etäisyyden perusteella noin 0,22 sekunnin välein. Latauspyyntöjä voi olla kesken yhdeksän. Yhden päivityksen aikana sovellus ottaa käyttöön korkeintaan viisi valmistunutta osaa ja tarkistaa 2,8 ms aikarajan osien välissä. Yksittäisen latauksen kesto voi ylittää rajan.

Kun keskimääräinen ruutuaika ylittää 39 ms kahdella peräkkäisellä kahden sekunnin jaksolla, peli lyhentää pienten yksityiskohtien piirtoetäisyyttä ja aikaistaa kevyempään malliin vaihtamista. Kevyessä tilassa pintojen lisätekstuurit ja raskaimmat kiillot jäävät pois. Veden piirtämiseen riittää yksi tekstuurinäyte. Kansikartan ollessa auki laivamalli piilotetaan kokonaan. Normaalitila palautuu kuuden peräkkäisen alle 35 ms jakson jälkeen.

| C++-testin valitsemat kolmiot | Normaali | Kevyt |
| --- | ---: | ---: |
| Ulkokuva | 129 219 | 129 219 |
| Venekansi | 234 394 | 220 329 |
| A-kannen pääportaikko | 314 428 | 272 058 |
| 42 näkymän keskiarvo | 193 213 | 169 893 |
| Suurin määrä testissä | 340 657 | 286 135 |

Luvut koskevat ulkokuvaa ja 41 siirtymäkohdetta ennen kameran näkökentän ulkopuolisten osien karsintaa. Ne kuvaavat geometriaa. Todelliset piirtokutsut, akun kulutus, lämpeneminen, muistin käyttö ja kuvataajuus selviävät laitetestissä.

Komentosillan erillinen ulkokamera säilyttää lähialueen yksityiskohdat tarkkoina. Kaukaiset rakenteet pysyvät kevyinä myös lähennettäessä. Alkutilassa valinta sisältää normaalitilassa 136 678 ja kevyessä tilassa 134 138 kolmiota. Suurimmalla lähennyksellä valinta pieneni kummassakin tilassa 214 955 kolmiosta 144 508 kolmioon.

## Valmistelu GitHubissa

[Prepare the Unreal Android project](https://github.com/Haiko650/titanic/actions/workflows/unreal.yml) tarkistaa reitit ja kaiteet, muuntaa mallin, varmistaa tiedostot ja suorittaa C++-testit Linuxissa. Se kääntää erillisen liikkumis- ja näkyvyystestin Androidin ARM64-arkkitehtuurille sekä tarkistaa kummankin HLSL-lausekkeen erikseen. Nämä tarkistukset eivät vielä kata Unreal-moduuleja tai Unrealin Android-varjostimia.

Kun työnkulun käynnistää käsin tai muutoksen viestissä on `[core-test]`, se suorittaa erillisen C++-testin myös Android 14 -emulaattorissa x86_64-arkkitehtuurilla. Testi käyttää samaa liikkumis- ja näkyvyyskoodia kuin Unreal-projekti. Se tarkistaa myös komentosillan molemmat siivet, ruorihuoneen ja lähikuvan geometriamäärät.

Työn tuotos **Titanic-UE57-prepared** sisältää projektin sekä valmiit syöttötiedostot editorille. GitHub säilyttää sen 30 päivää. Uuden voi tuottaa samalla työnkululla. Se ei sisällä Unreal Engineä, asennettavaa sovellusta tai allekirjoitusavaimia.

## Käännös Unreal-koneella

Tämän vaiheen voi suorittaa erillisellä Windows- tai Linux-koontikoneella. Android-puhelin ja Chromebook riittävät tulosten tarkasteluun. Käytä Unreal Engine 5.7 -asennusta, jossa ovat Android-tuki, toimiva C++-työkaluketju ja [Epicin Android-työkalut](https://dev.epicgames.com/documentation/en-us/unreal-engine/android-development-requirements-for-unreal-engine?application_version=5.7). Koontiskripti tarvitsee Python 3.9:n tai uudemman. Työkalut asennetaan ja lisenssit hyväksytään koontikoneella erikseen.

Pura valmistelupaketti puhtaaseen hakemistoon. Avaa sen Unreal-kansio ja suorita jompikumpi komennoista oman asennushakemiston mukaan.

```powershell
py -3 Tools/build.py --prepared --ue "C:\Program Files\Epic Games\UE_5.7"
```

```sh
python3 Tools/build.py --prepared --ue /opt/UE_5.7
```

Jos lähteenä on suoraan GitHubista haettu työpuu, jätä `--prepared` pois. Silloin Node.js 22 ja npm luovat BuildData-kansion ennen käännöstä. Komento `python3 Tools/build.py --check` tarkistaa valmistellut tiedostot ilman Unreal-asennusta.

Skripti kääntää ensin TitanicMobileEditorin. ShipBake-komento tuottaa 517 staattista malliosaa, neljä tekstuuria ja kolme materiaalia Content/Ship-kansioon. `--editor-only` pysähtyy tähän. Editorissa Play käynnistää kierroksen Entry-kartasta. Ilman lisävalitsinta RunUAT kokoaa ARM64- ja ASTC-testiversion LocalBuilds/Android-kansioon. Skripti tarkistaa myös APK-paketin rakenteen. Tunniste `fi.haiko650.titanicue` sallii aiemman pelin pitämisen rinnalla.

## Tarkistukset ilman editoria

Suorita Unreal-kansiossa Node.js 22:lla ja C++20-kääntäjällä. Materiaalitesti tarvitsee glslangValidator-ohjelman.

```sh
npm ci --ignore-scripts --no-audit --no-fund
npm test
bash Tests/shaders.sh
python3 Tools/build.py --check
```

C++-testi vertaa 3 521 liikkumisaskelta alkuperäisen pelin tuloksiin. Reitit kattavat kaikki lähtöpisteet, 20 suoraa porrasreittiä ja seitsemän haarautuvaa portaikkoa. Mukana ovat myös pääportaikon keskikaiteen molemmat puolet, kulku tähystyshytteihin ja ruorihuoneeseen sekä laadun automaattinen vaihto. `node tests/routes.mjs` tarkistaa alkuperäisen mallin yhteydet ja kaiteet projektin juuresta.

Valinnainen esikatselu vaatii lisäksi Linuxin EGL-tuen, SPIRV-Crossin ja Python-paketit moderngl, Pillow ja numpy. Ensimmäinen komento tuottaa yksittäiset testikuvat. Seuraavat kaksi tuottavat erillisen 360 asteen HTML-katselimen, joka toimii ilman verkkoyhteyttä.

```sh
bash Tests/preview.sh -1 -2 1 40 39 0 6 e6 15 25
bash Tests/preview.sh --cube
python3 Tests/viewer.py
```

Tiedostossa `BuildData/Titanic-1912-silta-360.html` on kymmenen näkymää sekä päivä- ja iltavalaistus. Ensimmäiset neljä näyttävät komentosillan ulkoa, ruorin vierestä, siiveltä ja ruorihuoneesta. Esikatselukuvat käyttävät neljän näytteen reunojen pehmennystä, jos piirtoympäristö tukee sitä. Puhelin näyttää vain valmiit kuvat. Katselinta ei pakata pelisovellukseen.

## Ennen jakelua puhelimelle

1. Varmista, että puhdas käännös onnistuu sekä Editorissa että Androidille. Tarkista erityisesti materiaalien käännös ja kaikkien malliosien löytyminen ilman verkkoyhteyttä.
2. Asenna testiversio Motorola Edge 70 -puhelimeen. Mittaa ulkokuva, venekansi, A-kannen portaikko ja D-kannen ruokasali 15 minuutin kierroksella. Kirjaa kuvataajuus ja ruutuajan 95. prosenttipiste alussa sekä lopussa.
3. Tarkista portaiden nousu ja lasku, keskikaide, kahden sormen eleet, päivän ja illan vaihto, taustalta palaaminen sekä ääni. Tarkkaile erityisesti sitä, häviääkö laivan osia käännöksissä.
4. Siirry kansikartalla vuorotellen konehuoneeseen ja venekannelle 20 kertaa. Tarkista muistinkäyttö, latausviiveet ja mahdolliset nykäykset. Säädä tarkkuutta ja latausmääriä mittausten perusteella.
