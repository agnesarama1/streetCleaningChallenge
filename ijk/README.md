# CLIPP · i, j, k

Hyrjet TXT janë kopje të pandryshuara nga [instance-generator](https://github.com/CLIPP-Optimization-Competition/instance-generator/tree/9bfb57894429cea424b0664b4b7fcc465be422d1/instances). Licenca e tyre është në inputs/LICENSE.

## Pse i.txt nuk ka zgjidhje valide

Vetëm një M dhe dy L mund të pastrojnë 56 rrugët e detyrueshme me kërkesë 20 ose 30. Kanë së bashku 3 × 110457 = 331371 sekonda. Një kalim në secilën prej këtyre rrugëve kërkon 292674 sekonda.

Marrim të gjitha kalimet e këtyre tri mjeteve si multigraf pa orientim. Çdo nyjë ka shkallë çift sepse të gjitha itineraret mbyllen në depo. Heqim nga një kalim të secilës prej 56 rrugëve të mësipërme. Mbeten 28 nyje me shkallë teke. Kalimet e mbetura mund të ndahen në shtigje që çiftojnë këto nyjë dhe cikle. Kjo vlen edhe kur mjetet kalojnë në rrugë opsionale apo i përsërisin kalimet.

Për çdo nyjë teke skripti gjen një numër të plotë r. Për çdo çift a, b kontrollon që r(a) + r(b) ≤ 2 × distanca minimale mes tyre, edhe duke lejuar kalim në të dyja drejtimet. Duke mbledhur për çdo çift, koha shtesë është të paktën 93337 / 2 = 46668.5 sekonda, pra së paku 46669 sekonda të plota. Koha e nevojshme është të paktën 339343, ose 7972 më shumë se buxheti. Ky argument nuk varet nga pikët apo zgjedhja e algoritmit. Prandaj ZIP-i përmban vetëm j dhe k.

## Metoda për j dhe k

Ndërtimi vendos së pari rrugët e detyrueshme në mjete të përshtatshme. Floyd–Warshall jep kohët dhe lidhjet minimale në grafikun e orientuar. Kërkimi deterministik heq dhe rifut grupe rrugësh, provon ndërrime mes mjeteve, optimizon drejtimet me programim dinamik dhe shkëmben fundet e itinerareve. Penalitetet për tejkalimin e kohës ndryshojnë sipas iterimit. Vetëm rezultatet e realizueshme ruhen. Nisjet pasuese përdorin itineraret tona të ruajtura. Nuk përdoret rastësi. Nuk ka provë optimaliteti për këto dy instanca.

## Verifikimi

Nga kjo dosje ekzekuto `python3 certificate.py` për provën e i dhe `python3 verify.py` për kontrollin e ZIP-it, dy validuesit lokalë dhe krahasimin me raportin e ruajtur të Graph Route Validator. Komanda `sh run.sh` rigjeneron j dhe k nga fillimi në dosje të re dhe i krahason bajt për bajt. Përdor Python 3.10+ dhe clang++ C++17. Kodi është për këto hyrje të kontrolluara.

## Rezultatet e validuara

| Instanca | Pikët | Koha maksimale | Kufiri |
|---|---:|---:|---:|
| i | E parealizueshme | — | 110457 |
| j | 0.8466884388600391 | 113663 | 113715 |
| k | 0.8455928103964112 | 153568 | 153676 |

Nëntotali i dy zgjidhjeve valide është 1.6922812492564503. Për i nuk është caktuar vlerë artificiale. Raporti GraphRouteValidator.json është gjeneruar lokalisht nga moduli WebAssembly i https://graph-route-validator.netlify.app/.

## Përmirësimi ndaj versionit 68e2775

Dy kalimet shtesë nisen nga zgjidhjet e mëparshme. Kalimi i fundit provon zhvendosjen e segmenteve me 2 deri në 6 rrugë dhe përmbysjen e rendit brenda itinerarit duke ruajtur drejtimet ligjore. Në j numri i rrugëve opsionale të pastruara u rrit nga 43 në 45 dhe në k nga 84 në 86. Pikët e përbashkëta u rritën me 0.0094308068. Koha totale e udhëtimit u rrit me 7939 sekonda, pa tejkaluar kufijtë e mjeteve.
