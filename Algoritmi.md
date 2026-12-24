# CLIPP me flotë të përzier

Rezultati është 0,4 × mbulimi + 0,6 × efikasiteti. Mbulimi nuk kalon 1 sepse çdo rrugë numërohet vetëm një herë. Efikasiteti nuk kalon 1 sepse kapaciteti i mjetit duhet të jetë të paktën sa kërkesa dhe humbja nuk mund të jetë negative. Pra kufiri është 1. Të dy komponentët arritën 1 në çdo qytet. Kjo provon optimalitetin për pikët. Për kohën e udhëtimit nuk kemi provë optimaliteti.

## Si ndërtohen itineraret

Përshtatëm kërkimin C++17 të optimizer.cpp. Ndajmë rrugët në tri grupe sipas kërkesës 10, 20 dhe 30. Për pastrim përdorim përkatësisht S, M dhe L. Kalimi pa pastrim lejohet edhe në rrugë të grupeve të tjera. Kjo zgjedhje e eliminon humbjen e ujit. Në një instancë tjetër mund të mos ketë mjaft mjete të një klase. Dështimi i metodës nuk do të provonte pamundësi.

Dijkstra nga depoja në grafikun e përmbysur jep kohën minimale të kthimit nga çdo nyjë. Nga pozicioni aktual kërkojmë fillimin më të afërt të një rruge të papastruar të klasës sonë. E pranojmë vetëm nëse afrimi, kalimi dhe kthimi në depo futen brenda kohës së mbetur. Provojmë dy mënyra për të zgjedhur mes rrugëve të disponueshme në të njëjtën nyjë. Njëra favorizon largimin nga depoja, tjetra kalimin më të shkurtër.

Për të shkurtuar itineraret numërojmë kalimet mbi secilën rrugë brenda klasës. Ruajmë kalimin e fundit të nevojshëm dhe rilidhim segmentet e ruajtura me shtigje minimale. Përsërisim katër herë duke alternuar rendin rritës dhe zbritës të ID-ve të mjeteve, pa asnjë zgjedhje të rastësishme. Për çdo klasë zgjedhim kohën totale më të ulët, pastaj më pak mjete aktive dhe më pas kohën maksimale më të ulët. Pastrimi caktohet vetëm një herë.

## Kompleksiteti deterministik

Nga rrënja e streetCleaningChallenge ekzekuto `sh run.sh` me Python 3.10+ dhe clang++ me C++17. Rezultatet krijohen në një dosje të re brenda build. Kodi C++ rrjedh nga clipp/optimizer.cpp i street-cleaning-optimization1. Dy validuesit, lexuesit, llogaritja e pikëve dhe tipat e të dhënave vijnë nga e njëjta depo lokale.

Le të jenë V nyjet, E rrugët dhe K automjetet e listuara. Çdo kërkim i suksesshëm heq një rrugë nga lista e punëve. Ka më së shumti E suksese dhe K kërkime të pasuksesshme për variant. Në çdo kalim shkurtimi, një rrugë mund të ruhet si segment i domosdoshëm vetëm kur mbetet një kopje. Prandaj ka më së shumti E segmente të tilla dhe K kthime në depo. Secila lidhje me Dijkstra kushton O((V+E) log(V+E+2)). Shtigjet minimale kanë më së shumti V−1 harqe. Dy variantet, tri klasat dhe katër kalimet janë konstante.

Me paraqitjen eksplicite të grafikut, koha e zgjidhësit është O((E+K)(V+E) log(V+E+2)). Numri i iteracioneve nuk varet nga vlera numerike e kufirit të kohës. Kjo është një heuristikë deterministike polinomiale. P dhe NP janë klasa problemesh vendimmarrjeje dhe P përfshihet në NP. Prova e kohës këtu nuk klasifikon problemin e përgjithshëm. Për këto tri hyrje, optimaliteti vërtetohet veçmas nga pikët.

## Rezultatet dhe verifikimi

Programi fillestar vetëm për L i refuzoi të tria hyrjet. Baza e krahasimit është zgjidhja e parë e vlefshme me flotë të përzier. Mesatarja e pikëve qëndroi 1. Koha e udhëtimit ra nga 19 267 958 në 18 596 442 sekonda të modelit. Dy variantet bashkë me shkurtimin kursyen gjithsej 671 516 sekonda ndaj bazës. Koha e pastrimit qëndroi 5 711 344 sekonda.

DP-Memo, DP-Memo me kërkim lokal dhe DP e thjeshtë arritën të njëjtat pikë në të tria rastet. DP-Memo përdori 374 mjete dhe 19 895 332 sekonda udhëtim. Metoda jonë përdori 99 mjete. Këto matje operative nuk janë konfirmuar si kritere renditjeje. Benchmark-u lokal vendosi kufi 6 sekonda për proces, përfshirë leximin dhe validimin, me deri në tri procese paralelisht. Në testin e veçantë prej 6 sekondash, mixed e tejkaloi afatin për Chongqing. Ekzekutimi i plotë i validuar raportohet në scores.csv. Timeout do të thotë se testi nuk përfundoi në atë afat. Krahasimet e shpejtësisë janë orientuese. Memoria tregon kulmin për proces në bajtë, pa mbledhur proceset paralele.

Për kohën e ciklit final kemi mbledhur kompilimin, ekzekutimin paralel, kontrollin e bazës dhe rezultatit, paketimin dhe rikontrollin. Provat eksploruese, krijimi i bazës dhe benchmark-u maten veçmas nga ky cikël. Leximi i hyrjes dhe Dijkstra e kthimit maten bashkë.

ZIP-i përmban vetëm tre skedarë *_solution.txt. I rilexuam me strict=True, kontrolluam mbulimin pa dublikime dhe verifikuam pikët me clipp.scoring dhe clipp.dp.objective. Pas rihapjes verifikuam CRC, emrat, përmbajtjen bajt për bajt dhe përsëritëm të dy kontrollet.
