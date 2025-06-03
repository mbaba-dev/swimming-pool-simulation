# Dokumentacja projektu - **Symulacja Basenu**

## Wykonujący zadanie
* Łukasz Forenc
* Mateusz Jan Bąba

## Założenia symulacji

* Symulacja działa w dyskretnych jednostkach czasu - 5-minutowych tickach.
* Cena biletów zależy od rodzaju biletu oraz od tego czy klientowi przysługuje ulga
* Basen ma zdefiniowaną ilość pracowników, torów pływackich i atrakcji, ustawianą w pliku konfiguracyjnym.
* Istnieją różne kategorie torów pływackich (np. początkujący, średniozaawansowany, zaawansowany) z przypisanymi poziomami umiejętności.
* Każdy tor pływacki i atrakcja mają ograniczoną pojemność (maksymalna liczba klientów jednocześnie).
* Klient wybiera losowy z predefiniowanych typów bilety (np. 1h, 2h...).
* Klienci mogą kupować bilety ulgowe, jeżeli są do tego uprawnieni.
* W każdej jednostce czasu istnieje prawdopodobieństwo pojawienia się nowego klienta, które można ustawić w pliku konfiguracyjnym.
* Klienci mają preferencje dotyczące wyboru torów i atrakcji, zgodne z ich umiejętnościami i dostępnością.
* Instruktorzy są dostępni w określonych godzinach i mogą obsługiwać ograniczoną liczbę klientów.
* Pracownicy, tacy jak i kasjerzy, mają przypisane role i mogą być zajęci obsługą klientów.
* Obsługa kasy trwa określoną liczbę jednostek czasu.
* Po zakupie biletu klient otrzymuje paragon.
* Zbiór paragonów zostaje przekazany do pliku 
* Symulacja zbiera statystyki dotyczące liczby klientów, wykorzystania torów i atrakcji oraz kosztów.
* 

## Główne klasy i ich role

* `Simulation` - klasa zarządzająca przebiegiem symulacji, aktualizująca stan basenu i klientów.
* `Pool` - reprezentuje basen, zarządza atrakcjami, pracownikami i klientami.
* `Attraction` - klasa bazowa dla atrakcji basenowych, takich jak `Track`, `Jaccuzi`, `Sauna`, `Slide`.
* `Employee` - klasa bazowa dla pracowników, z klasami pochodnymi: `Cashier`, `Instructor`, `Lifeguard`.
* `Client` - reprezentuje klienta basenu, z informacjami o bilecie, umiejętnościach, aktualnie wybranych atrakcjach.
* `Config` - ładuje konfigurację basenu z pliku JSON, w tym pracowników, atrakcji, torów i innych parametrów.
* `Receipt` - reprezentuje paragon za zakupiony bilet.
* `PoolStatistics` - zbiera i przetwarza statystyki dotyczące pracy pracowników i wykorzystania atrakcji.
* `Time` i `TimeOfDay` - klasy do zarządzania czasem w symulacji.
* `Random` - narzędzia do generowania losowych wartości i klientów.
* `Enums` - definicje i konwersje typów wyliczeniowych, np. poziomów umiejętności.

## Pliki konfiguracyjny

Konfiguracja basenu jest wczytywana z pliku JSON znajdującego się w katalogu `configs/`. Plik definiuje liczbę i parametry pracowników, atrakcji, torów, a także prawdopodobieństwa zdarzeń losowych i czasy obsługi.

## Diagram klas
![Diagram klas](./classes.png)

## Podział obowiązków w zespole

### Mateusz Bąba
* Klasy zajmujące się obsługą czasu w symulacji (`Time` i klasy pochodne)
* Klasy reprezentujące klienta `Client` oraz paragon `Receipt`.
* Klasy związane ze statystykami `PoolStatistics`.

### Łukasz Forenc
* Implementacja klas atrakcji (`Attraction` i klasy pochodne).
* Implementacja klas pracowników (`Employee` i klasy pochodne).
* Klasa konfiguracji `Config`.
* Implementacja głównej klasy symulacji `Simulation`.
