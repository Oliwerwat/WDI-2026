# 1. **Zgadnij liczbę**

   Napisz program w C prowadzący grę w zgadywanie liczby.

   ### Cel gry

   Komputer wybiera jedną liczbę całkowitą z przedziału **od 1 do 100 włącznie**. Gracz próbuje ją odgadnąć, a komputer po każdej poprawnej próbie podaje wskazówkę. Gra kończy się dopiero po trafieniu.

   ### Co ma robić program

   - Wylosuj sekretną liczbę na początku gry. Nie wyświetlaj jej i nie zmieniaj po kolejnych próbach.
   - Wczytuj propozycje gracza, po jednej liczbie.
   - Jeżeli propozycja jest mniejsza od sekretnej liczby, wypisz **„większa”**: oznacza to, że gracz powinien szukać większej liczby.
   - Jeżeli propozycja jest większa od sekretnej liczby, wypisz **„mniejsza”**.
   - Po trafieniu wypisz **„trafiono”** oraz liczbę wykorzystanych prób i zakończ grę.
   - Liczbę spoza przedziału 1–100 odrzuć z czytelnym komunikatem. Nie doliczaj jej do prób. Ponowne podanie tej samej liczby z poprawnego zakresu jest kolejną próbą.

   ### Przykład rozgrywki

   W tym przykładzie komputer wylosował **73**. To informacja dla czytelnika — program nie pokazuje jej graczowi.

   | Kolejna wpisana liczba | Reakcja programu | Liczba zaliczonych prób |
   | --- | --- | ---: |
   | `50` | większa | 1 |
   | `101` | liczba poza zakresem | 1 |
   | `90` | mniejsza | 2 |
   | `73` | trafiono; liczba prób: 3 | 3 |

   Jeżeli pierwsza wpisana liczba jest równa sekretnej, gracz wygrywa w **1 próbie**, a nie w 0 próbach. Gra ma działać także wtedy, gdy komputer wylosuje 1 albo 100.

   ### Losowanie — potrzebne narzędzia

   W standardowej bibliotece C dostępne są:

   | Narzędzie | Do czego służy |
   | --- | --- |
   | `rand()` z `<stdlib.h>` | Zwraca kolejną liczbę pseudolosową od 0 do `RAND_MAX`. |
   | `srand(...)` z `<stdlib.h>` | Ustawia początek sekwencji liczb pseudolosowych. |
   | `time(NULL)` z `<time.h>` | Pozwala wykorzystać bieżący czas do ustawienia ziarna. |

   Na początku programu możesz jednokrotnie wykonać `srand((unsigned)time(NULL));`. Wyrażenie `rand() % 100 + 1` daje liczbę z potrzebnego przedziału. Dwa uruchomienia mogą wylosować tę samą liczbę — nie oznacza to błędu.

   ### Na co zwrócić uwagę

   Komunikaty „większa” i „mniejsza” odnoszą się do sekretnej liczby. Odrzucona propozycja nie zmienia licznika prób. Po trafieniu program nie wczytuje kolejnej propozycji.

# 2. **Kod sejfu**

   Napisz program w C prowadzący grę w odgadywanie kodu sejfu.

   ### Cel gry

   Sejf otwiera czterocyfrowy kod. Po każdej próbie otrzymujesz informację o trafionych cyfrach, ale bez wskazania, które to cyfry.

   Na początku komputer losuje liczbę od **0 do 9999 włącznie** i traktuje ją jako kod o długości dokładnie czterech cyfr. Przykładowo 7 oznacza `0007`, a 123 oznacza `0123`. Kod pozostaje niezmienny i ukryty przez całą grę. **Zera na początku i powtarzające się cyfry są dozwolone.**

   ### Dane i wynik jednej próby

   Użytkownik wpisuje napis złożony z dokładnie czterech cyfr, np. `0037`. Możesz zakładać, że format wpisu jest poprawny.

   Po każdej próbie wypisz podpowiedź **`X | Y`**:

   - **X** — liczba cyfr, które są takie same jak w kodzie i stoją na tych samych pozycjach.
   - **Y** — liczba pozostałych cyfr, które występują w kodzie, ale na innych pozycjach.

   Każde wystąpienie cyfry można wykorzystać tylko raz. Cyfry już zaliczone do X nie mogą ponownie zwiększać Y. Jeżeli w kodzie są dwa zera, cztery zera w próbie nie mogą dać czterech trafień.

   | Sekretny kod | Próba | Podpowiedź | Wyjaśnienie |
   | --- | --- | --- | --- |
   | `5072` | `5207` | `1 \| 3` | Piątka jest na swoim miejscu; pozostałe trzy cyfry występują na innych pozycjach. |
   | `0012` | `0000` | `2 \| 0` | Dwa zera są na swoich miejscach. W kodzie nie ma kolejnych zer do dopasowania. |
   | `0012` | `1100` | `0 \| 3` | Można dopasować dwa zera i tylko jedną jedynkę. Żadna cyfra nie jest na właściwej pozycji. |
   | `1122` | `2211` | `0 \| 4` | Wszystkie cztery wystąpienia cyfr pasują, ale każde jest na innej pozycji. |

   ### Przykład pełnej rozgrywki

   Sekretny kod na potrzeby przykładu: **`0012`**.

   | Numer próby | Wpis użytkownika | Reakcja programu |
   | ---: | --- | --- |
   | 1 | `0000` | `2 \| 0` |
   | 2 | `0102` | `2 \| 2` |
   | 3 | `0012` | `4 \| 0`, następnie informacja o wygranej w 3 próbach |

   Każdy wpis jest jedną próbą, również powtórzenie wcześniejszego kodu. Program kończy grę przy `4 | 0`. Nie wprowadzaj limitu liczby prób.

   ### Na co zwrócić uwagę

   Zera na początku są częścią kodu. Dopasowaniu podlegają konkretne wystąpienia cyfr, więc suma X + Y nie może przekroczyć 4. Nadmiarowe kopie cyfry w próbie nie zwiększają liczby trafień.

# 3. **Odważniki po obu stronach wagi**

   Napisz program w C znajdujący ustawienie odważników spełniające poniższe warunki.

   ### Cel zagadki

   Na lewej szalce stoi przedmiot. Do dyspozycji masz cztery odważniki: **1 g, 3 g, 9 g i 27 g**, po jednej sztuce każdego. Masz zrównoważyć wagę, używając możliwie najmniejszej liczby odważników.

   ### Dane i dozwolone ustawienia

   Wczytaj masę przedmiotu: jedną liczbę całkowitą **od 1 do 40 gramów**. Przedmiot przez cały czas pozostaje na lewej szalce.

   Każdy odważnik może znaleźć się:

   - na lewej szalce, razem z przedmiotem;
   - na prawej szalce;
   - poza wagą, czyli nie zostać użyty.

   Jednego odważnika nie wolno położyć po obu stronach ani wykorzystać kilka razy. Masa lewej strony obejmuje **przedmiot oraz odważniki**; masa prawej strony obejmuje tylko odważniki.

   ### Co wypisać

   Podaj osobno odważniki z lewej i z prawej szalki, na każdej liście od najmniejszego do największego. Jeżeli lista jest pusta, wypisz `brak`. Nie wpisuj masy przedmiotu na listę odważników. Podaj także łączną liczbę użytych odważników — liczymy sztuki, nie sumę ich mas.

   ### Przykłady

   | Masa przedmiotu | Odważniki po lewej | Odważniki po prawej | Liczba użytych | Sprawdzenie równowagi |
   | ---: | --- | --- | ---: | --- |
   | 2 | 1 | 3 | 2 | 2 + 1 = 3 |
   | 8 | 1 | 9 | 2 | 8 + 1 = 9 |
   | 20 | 1, 9 | 3, 27 | 4 | 20 + 1 + 9 = 3 + 27 |
   | 40 | brak | 1, 3, 9, 27 | 4 | 40 = 1 + 3 + 9 + 27 |

   Przykładowy wynik programu dla wejścia `8`:

   ```text
   Lewa: 1
   Prawa: 9
   Liczba odwaznikow: 2
   ```

   ### Na co zwrócić uwagę

   Odważnik na lewej szalce zwiększa masę tej strony. Samo znalezienie odważników sumujących się do masy przedmiotu nie wyczerpuje dozwolonych ustawień.

# 4. **Krok, który ocali wskazaną osobę**

   Napisz program w C dobierający krok odliczania i wypisujący przebieg rozgrywki.

   ### Cel zagadki

   Osoby o numerach od 1 do n stoją w kręgu, w kolejności numerów. Chcesz dobrać sposób odliczania tak, aby na końcu pozostała wskazana osoba.

   Wczytaj dwie liczby:

   - **n** — liczba osób, od 2 do 30;
   - **cel** — numer osoby, która ma pozostać, od 1 do n.

   ### Zasady jednej rozgrywki

   Dla ustalonego kroku **k**:

   - Pierwsze odliczanie zaczyna się od osoby 1. Osoba rozpoczynająca odliczanie otrzymuje numer odliczania **1**, a nie 0.
   - Osoba, na którą wypada k, odpada z kręgu.
   - Kolejne odliczanie rozpoczyna osoba stojąca bezpośrednio za usuniętą. Ona otrzymuje numer odliczania 1.
   - Liczymy tylko osoby nadal obecne. Po ostatniej obecnej osobie wracamy do pierwszej; odliczanie może wykonać więcej niż jedno okrążenie.
   - Numery osób pozostają niezmienne. Po odpadnięciu osoby 2 pozostałe osoby nie dostają nowych numerów.
   - Rozgrywka kończy się, kiedy pozostaje jedna osoba. Nie dopisujemy jej do listy odpadających.

   **Przykład samych reguł:** przy n = 5 i k = 2 odpadają kolejno osoby `2, 4, 1, 5`, a pozostaje osoba `3`.

   ### Co ma znaleźć program

   Rozpatruj tylko kroki **od 1 do n włącznie**. Wypisz najmniejsze k, dla którego pozostaje osoba o numerze cel, oraz kolejność odpadania pozostałych n − 1 osób. Każda sprawdzana rozgrywka zaczyna się od pełnego kręgu i od osoby 1.

   Jeżeli żaden krok z tego zakresu nie daje żądanego zwycięzcy, wypisz `brak`. Nie szukaj wtedy kroków większych od n.

   ### Przykłady wejścia i wyjścia

   Wejście:

   ```text
   5 3
   ```

   Wyjście:

   ```text
   Krok: 2
   Odpadaja: 2 4 1 5
   Pozostaje: 3
   ```

   Wejście:

   ```text
   5 5
   ```

   Wyjście:

   ```text
   Krok: 1
   Odpadaja: 1 2 3 4
   Pozostaje: 5
   ```

   Dla wejścia `4 3` wynikiem jest `brak`. To oznacza brak odpowiedniego kroku w przedziale 1–4, a nie brak osoby 3 w początkowym kręgu.

   ### Na co zwrócić uwagę

   Numer osoby nie zmienia się wraz z jej aktualnym miejscem w kręgu. Po usunięciu ostatniej osoby w bieżącym porządku odliczanie przechodzi do pierwszej nadal obecnej. Krok k może być większy od liczby pozostałych osób. Każda nowa rozgrywka rozpoczyna się od pełnego kręgu.

# 5. **Dwie grupy o jednakowej sumie**

   Napisz program w C znajdujący podział elementów na dwie grupy zgodnie z poniższymi zasadami.

   ### Cel zagadki

   Masz podzielić elementy na dwie grupy o **jednakowej liczebności i jednakowej sumie wartości**. Nie zawsze jest to możliwe.

   ### Dane wejściowe

   Wczytaj parzystą liczbę **n od 2 do 12**, a potem n liczb całkowitych **od 1 do 30**. Elementy otrzymują indeksy od 1 do n zgodnie z kolejnością wczytania.

   Indeks to numer elementu, a nie jego wartość. Jeżeli wejście zawiera `2 2 2 2`, są to cztery osobne elementy o indeksach 1, 2, 3 i 4.

   ### Warunki poprawnego podziału

   - Każdy element ma trafić do dokładnie jednej grupy. Niczego nie pomijaj i nie wykorzystuj ponownie.
   - Każda grupa ma mieć dokładnie n/2 elementów.
   - Suma wartości w pierwszej grupie ma być równa sumie wartości w drugiej.
   - Pierwsza grupa musi zawierać element o indeksie 1. Dzięki temu zamiana nazw grup nie tworzy drugiej odpowiedzi na to samo rozwiązanie.

   ### Który wynik wybrać

   Wypisz **indeksy pierwszej grupy**, rosnąco. Druga grupa składa się ze wszystkich pozostałych indeksów i nie trzeba jej wypisywać.

   Jeżeli istnieje kilka poprawnych pierwszych grup, wybierz tę o **leksykograficznie najmniejszej liście indeksów**. Porównuj indeksy jako liczby, od lewej do prawej. O kolejności decyduje pierwsza różnica. Na przykład lista `1 2 6` jest wcześniejsza niż `1 3 4`, bo na drugiej pozycji 2 jest mniejsze od 3. Suma indeksów nie decyduje o kolejności.

   Jeżeli nie ma poprawnego podziału, wypisz `brak`.

   ### Przykłady

   Wejście:

   ```text
   4
   1 4 2 3
   ```

   Wyjście:

   ```text
   1 2
   ```

   Wybrane elementy mają wartości 1 i 4, a pozostałe 2 i 3. Obie grupy zawierają po dwa elementy i mają sumę 5.

   | n | Wartości w kolejności wczytania | Wynik | Dlaczego? |
   | ---: | --- | --- | --- |
   | 4 | `2 2 2 2` | `1 2` | Podziałów jest kilka; wybieramy najmniejszą listę indeksów zawierającą 1. |
   | 6 | `1 1 1 1 2 2` | `1 2 5` | Obie grupy mają po trzy elementy i sumę 4. |
   | 4 | `1 1 1 5` | `brak` | Całość ma sumę 8, ale żadna para nie ma sumy 4. |
   | 2 | `3 3` | `1` | Pierwsza grupa zawiera pierwszy element, druga — drugi. |

   ### Na co zwrócić uwagę

   Równe sumy nie wystarczą, jeżeli grupy mają różną liczbę elementów. Równe wartości nie oznaczają tego samego elementu. Przy braku poprawnego podziału wynikiem jest „brak”, a spośród wielu poprawnych podziałów obowiązuje wskazana kolejność list indeksów.
