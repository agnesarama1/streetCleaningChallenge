# CLIPP · j, k, m

Hyrjet vijnë nga [instance-generator](https://github.com/CLIPP-Optimization-Competition/instance-generator/tree/9bfb57894429cea424b0664b4b7fcc465be422d1/instances). Skedari m.txt ka identifikuesin Git da2bcba0e299ded9aaca8bfe065ce84fc74725fd. Zgjidhjet për j dhe k janë nga versioni d9e8e12 i streetCleaningChallenge. Skedari i.txt nuk përfshihet në këtë grup.

## Riprodhimi

Nga dosja jkm në streetCleaningChallenge ekzekuto `python3 verify.py` për të kontrolluar ZIP-in dhe pikët me të dy validuesit lokalë. Raporti GraphRouteValidator.json është rezultati i modulit WebAssembly të https://graph-route-validator.netlify.app/ mbi zgjidhjet e nxjerra nga ZIP-i. Skripti kontrollon përputhjen e pikëve me raportin e ruajtur.

Ekzekuto `sh run.sh` për të rindërtuar m nga e para me clang++ dhe C++17. Skripti krijon një dosje të re dhe kontrollon përputhjen e zgjidhjes me skedarin e ruajtur. Për j dhe k përdor skriptin në dosjen ijk të depos.

## Metoda

Për m, mbulimi ka peshë 0.7 dhe efikasiteti 0.3. Zgjidhësi përdor lidhje minimale në grafikun e orientuar, futje të rrugëve sipas kapacitetit, programim dinamik për orientimin, zhvendosje blloqesh, përmbysje të segmenteve dhe shkëmbime ndërmjet automjeteve. Etapat vijuese nisen nga itineraret e validuara të etapës paraprake. Kërkimi teston kosto të ndryshme të kohës sipas klasës së mjetit dhe zëvendësime të rrugëve opsionale. Numrat e varianteve caktojnë rendin e lëvizjeve dhe penalitetet. Nuk përdoret gjenerator i rastësishëm.

## Kufiri i sipërm

Komanda `python3 bound.py` llogarit një kufi për m me aritmetikë të plotë. Për çdo klasë vendosim një çmim jonegativ për sekondë. Shtojmë në objektiv vlerën e gjithë buxhetit të secilës klasë dhe zbresim vetëm koston e kohës së pastrimit të rrugëve të zgjedhura. Ky veprim mund vetëm ta rrisë vlerën e çdo plani të vlefshëm. Lejojmë më pas që çdo rrugë të zgjedhë veçmas klasën më të favorshme që e përballon kërkesën. Rrugët opsionale mund të anashkalohen. Kufiri 0.8809129583 nuk tregon se kjo vlerë mund të arrihet.

Kontrolli i dytë me `python3 check_bound.py` përdor lexuesin e depos dhe fraksione të sakta. Çmimet janë 135, 231 dhe 127 të miliardtat e pikës për sekondë për S, M dhe L. Për çdo rrugë j dhe kapacitet të lejuar c, kontributi është 0.7 × gjatësia / 3893077 − 0.3 × gjatësia × (c − kërkesa) / 38604600. Prej tij zbresim çmimin e klasës shumëzuar me kohën e rrugës. Mbi shumën e kontributeve më të mira shtojmë konstantën 0.3 dhe buxhetin e plotë të vlerësuar me këto çmime.

| Pjesa | Vlera |
|---|---:|
| Konstanta | 0.300000000000 |
| Buxheti i flotës | 0.374353240000 |
| Rrugët e detyrueshme | 0.057262491130 |
| Rrugët opsionale | 0.149305389227 |
| Kufiri i sipërm | 0.880921120357 |

Edhe ky kufi i dytë përjashton 0.89, përfshirë rrumbullakimin e zakonshëm në dy shifra. Për një krahasim duhen të njëjtat hyrje dhe formula e njëjtë. Skriptet nuk pretendojnë optimalitet të itinerareve të gjetura.
