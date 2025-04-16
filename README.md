# Dokumentacja wstępna - **Symulacja Basenu**

## Wykonujący zadanie
* Łukasz Forenc
* Mateusz Jan Bąba

## Przyjęte założenia

* Symulacja będzie działać w dyskretnych jednostkach czasu - w minutach.
* Cena biletów i dostępność instruktorów jest zależna od pory dnia i dnia tygodnia.
* Basen ma zdefiniowaną ilość pracowników, torów pływackich i atrakcji, ustawianą w pliku konfiguracyjnym.
* Określone kategorie torów (np. początkujący, średniozaawansowani, zaawansowani) z przypisanymi głębokościami.
* Każdy tor pływacki i atrakcja ma ograniczoną pojemność (maksymalna liczba klientów jednocześnie).
* Klient wybiera losowy z predefiniowanych typów bilety (np. 1h, 2h...).
* Klienci mogą kupować bilety ulgowe, jeżeli są do tego uprawnieni.
* W każdej jednostce czasu jest szansa na pojawienie się nowego klienta (zależna od pory dnia).
* Klienci mają preferencje dotyczące rodzaju toru pływackiego (zgodnie z ich umiejętnościami) i atrakcji.
* Instruktorzy mogą być dostępni w określonych godzinach.
* Pracownicy (ratownicy) są przypisani do określonych obszarów i mogą być zajęci interwencją.
* Obsługa kasy zajmuje określoną liczbę jednostek czasu.
* Klienci losowo wybierają dostępne tory lub atrakcje, uwzględniając swoje preferencje i dostępność.
* Możliwość wystąpienia zdarzeń losowych (potrzeba interwencji ratownika).
* Symulacja będzie zbierać statystyki dotyczące liczby klientów, czasu oczekiwania, wykorzystania torów i atrakcji, itp.
* Możliwość tworzenia się kolejek do kasy, torów lub atrakcji, jeśli osiągną maksymalną pojemność.
* Klienci mają przypisany poziom umiejętności pływackich, który wpływa na wybór toru.
* Symulacja uwzględnia proces wydawania paragonu po zakupie biletu.

## Plan klas
![Class Diagram](./classes.png)

## Podział obowiązków w zespole

### Mateusz Bąba
 * Część głównej klasy symulacji - `Simulation`
 * Klasa reprezentująca statystiki - `Statistics`
 * Klasa reprezentująca klienta - `Client`
 * Klasa reprezentująca paragon - `Receipt`
 * Klasa reprezentująca plik logu - `LogFile`

### Łukasz Forenc
 * Część głównej klasy symulacji - `Simulation`
 * Atrackje i klasy pochodne - `Attraction`
 * Pracownicy i klasy pochodne - `Employee`
 * Klasa reprezentująca plik konfiguracyjny - `ConfigFile`
