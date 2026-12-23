# Smart Fan Controller

[![CI](https://github.com/Lazur05/smart-fan-controller/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/Lazur05/smart-fan-controller/actions/workflows/ci.yml)
[![Release](https://img.shields.io/github/v/tag/Lazur05/smart-fan-controller?label=release)](https://github.com/Lazur05/smart-fan-controller/tags)
[![License: MIT](https://img.shields.io/github/license/Lazur05/smart-fan-controller)](LICENSE)
![PlatformIO](https://img.shields.io/badge/PlatformIO-build-orange?logo=platformio&logoColor=white)
![Arduino Uno](https://img.shields.io/badge/Arduino-Uno-00878F?logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/C%2B%2B-11-00599C?logo=cplusplus&logoColor=white)
[![Wokwi](https://img.shields.io/badge/Wokwi-try_online-8A2BE2)](https://wokwi.com/projects/484037462188547073)

[English](README.md) | **Polski**

Wentylator sterowany temperaturą na Arduino Uno. Czujnik DHT11 mierzy temperaturę, potencjometrem ustawia się temperaturę zadaną, a wentylator DC sterowany przez L293D kręci się tym szybciej, im cieplej jest w pomieszczeniu. Dioda RGB i buzzer sygnalizują stan systemu, a pilotem IR przełącza się tryb automatyczny i ręczny oraz potwierdza alarmy.

Projekt jest zbudowany w PlatformIO, podzielony na moduły, pokryty testami jednostkowymi uruchamianymi na PC, sprawdzany przez GitHub Actions przy każdym pushu i można go uruchomić w symulatorze Wokwi bez żadnego sprzętu.

![Smart Fan Controller w działaniu](docs/images/hero.gif)

---

## Spis treści

- [Funkcje](#funkcje)
- [Symulacja online](#symulacja-online)
- [Sprzęt](#sprzęt)
- [Połączenia](#połączenia)
- [Pilot](#pilot)
- [Jak to działa](#jak-to-działa)
- [Architektura oprogramowania](#architektura-oprogramowania)
- [Budowanie i wgrywanie](#budowanie-i-wgrywanie)
- [Testy i CI](#testy-i-ci)
- [Konfiguracja](#konfiguracja)
- [Rozwiązywanie problemów](#rozwiązywanie-problemów)
- [Znane ograniczenia](#znane-ograniczenia)
- [Plany rozwoju](#plany-rozwoju)
- [Historia wersji](#historia-wersji)
- [Licencja](#licencja)

---

## Funkcje

- **Proporcjonalne sterowanie wentylatorem.** Prędkość rośnie liniowo z nadwyżką temperatury ponad setpoint: od minimalnego PWM, przy którym silnik rusza, do 100% przy +5 °C.
- **Histereza.** Wentylator włącza się przy setpoincie + 1 °C, a wyłącza przy setpoincie, więc nie „klika”, gdy odczyt waha się przy progu.
- **Fail-safe.** Po 3 błędnych odczytach czujnika z rzędu temperatura jest traktowana jako nieznana, a wentylator pracuje na pełnej mocy.
- **Maszyna stanów z priorytetami:** `FAULT > ALARM > WARN > OK`, pokazywana diodą RGB.
- **Nieblokujący buzzer alarmowy** z różnymi rytmami dla `ALARM` i `FAULT`. W programie nie ma ani jednego `delay()`.
- **Pilot IR:** tryby AUTO / MANUAL z przełączaniem bezuderzeniowym, ręczne stopnie prędkości i potwierdzanie alarmu.
- **Wyświetlacz LCD 16×2 (I2C)** z temperaturą, wilgotnością, setpointem lub trybem, prędkością wentylatora i własną ikoną dzwonka przy potwierdzonym alarmie.
- **Testy jednostkowe** całej logiki sterowania (22 testy, Unity, uruchamiane na PC).
- **CI** w GitHub Actions: testy, build firmware dla płytki i dla symulatora.
- **Symulacja w Wokwi** z tego samego kodu źródłowego, przełączana flagą kompilacji.

---

## Symulacja online

[![Symulacja Wokwi](docs/images/wokwi.png)](https://wokwi.com/projects/484037462188547073)

**[▶ Otwórz symulację w Wokwi](https://wokwi.com/projects/484037462188547073)**

Suwakami czujnika DHT22 zmieniasz temperaturę i wilgotność, potencjometrem setpoint, a wirtualnym pilotem przełączasz tryby.

Symulacja różni się od prawdziwego układu w kilku miejscach:

| Prawdziwy układ | Wokwi | Dlaczego |
|---|---|---|
| DHT11 | DHT22 | Wokwi ma tylko model DHT22 |
| L293D + wentylator DC | dioda LED na D9 (jasność = wypełnienie PWM) | Wokwi nie ma L293D ani silnika DC |
| kody pilota LAFVIN | kody pilota Wokwi | różne piloty wysyłają różne komendy NEC |

Wszystkie różnice są obsłużone w `include/config.h` flagą kompilacji `SIMULATION`. Logika sterowania jest dokładnie taka sama.

> Projekt online jest kopią kodu odpowiadającą wydaniu **v1.0**. Aby zasymulować aktualny kod, zbuduj środowisko `wokwi` i uruchom je przez [rozszerzenie Wokwi dla VS Code](https://docs.wokwi.com/vscode/getting-started) (zobacz [Budowanie i wgrywanie](#budowanie-i-wgrywanie)).

---

## Sprzęt

| Element | Ilość | Uwagi |
|---|---|---|
| Arduino Uno R3 / lub zamiennik UNO R3 | 1 | |
| LCD 1602 z konwerterem I2C (PCF8574) | 1 | adres `0x27` |
| Moduł DHT11 (temperatura i wilgotność) | 1 | moduł 3-pinowy z rezystorem podciągającym |
| Potencjometr 10 kΩ | 1 | setpoint |
| Sterownik silnika L293D | 1 | używany kanał 1, kanał 2 wyłączony |
| Mały silnik DC ze śmigłem | 1 | |
| Moduł zasilania MB102 + zasilacz 9 V | 1 | zasilanie silnika, zobacz [Znane ograniczenia](#znane-ograniczenia) |
| Dioda RGB, wspólna katoda | 1 | + 3 × rezystor 220 Ω |
| Buzzer aktywny | 1 | |
| Moduł odbiornika IR + pilot NEC | 1 | zestaw LAFVIN |
| Kondensator elektrolityczny 1000 µF | 1 | na szynie zasilania silnika |
| Płytka stykowa i przewody | | |

---

## Połączenia

### Mapa pinów

| Element | Pin Arduino | Uwagi |
|---|---|---|
| LCD SDA / SCL | A4 / A5 | sprzętowe I2C |
| DHT11 DATA | D2 | |
| Potencjometr (środkowa nóżka) | A0 | skrajne nóżki do 5 V i GND |
| L293D EN1 (pin 1) | D9 | PWM, Timer1 |
| L293D IN1 (pin 2) | D8 | |
| L293D IN2 (pin 7) | D7 | |
| Dioda RGB R / G / B | D5 / D6 / D10 | każda przez 220 Ω |
| Buzzer aktywny | D4 | |
| Odbiornik IR OUT | D12 | |

Biblioteka IRremote na Uno używa **Timera2**, który odpowiada też za PWM na pinach D3 i D11. Dlatego wentylator i dioda korzystają z D5, D6, D9 i D10.

### L293D

| Pin L293D | Podłączony do |
|---|---|
| 1 (EN1) | D9 |
| 2 (IN1) | D8 |
| 3 (OUT1) | przewód silnika 1 |
| 4, 5, 12, 13 (GND) | masa strony silnika |
| 6 (OUT2) | przewód silnika 2 |
| 7 (IN2) | D7 |
| 8 (VCC2, zasilanie silnika) | szyna +5 V strony silnika (MB102) |
| 9 (EN2) | GND (kanał 2 wyłączony) |
| 16 (VCC1, zasilanie logiki) | 5 V Arduino |

### Zasilanie

Płytka stykowa jest podzielona na dwie strefy zasilania:

```
5V Arduino ──► szyna logiki  ──► LCD, DHT11, potencjometr, dioda RGB, buzzer, odbiornik IR, L293D VCC1
5V MB102   ──► szyna silnika ──► L293D VCC2 (+ kondensator 1000 µF)

GND: GND Arduino ── masa szyny logiki ── jeden mostek ── masa szyny silnika
```

- Szyny `+` obu stron **nigdy** nie są ze sobą połączone. Wspólna jest tylko masa.
- Wszystkie piny masy L293D idą do masy **strony silnika**, więc prąd silnika nie płynie przez masę logiki.
- Zworka MB102 po stronie logiki jest wyjęta (albo ustawiona na OFF).

---

## Pilot

| Przycisk (LAFVIN) | Przycisk (Wokwi) | AUTO | MANUAL |
|---|---|---|---|
| **OK** | Play | przejście do MANUAL z zachowaniem bieżącej prędkości | powrót do AUTO |
| **▲** | + | — | szybciej (z 0 od razu do minimalnej prędkości startu) |
| **▼** | − | — | wolniej (poniżej minimum od razu do 0) |
| **0** | 0 | — | stop |
| **\*** | C | potwierdzenie alarmu | potwierdzenie alarmu |

Przytrzymanie ▲ lub ▼ powtarza krok. Przytrzymanie OK albo \* liczy się jako jedno naciśnięcie.

---

## Jak to działa

### Wyświetlacz

```
T:24.5°C H: 45%🔔      ← temperatura | wilgotność | alarm potwierdzony
Set: 26°C F: 69%       ← setpoint (albo „MANUAL”) | prędkość wentylatora (wypełnienie PWM)
```

### Sterowanie wentylatorem (AUTO)

1. Potencjometr ustawia temperaturę zadaną: **20–35 °C** co 1 °C. Odczyt jest uśredniany z 8 próbek, żeby usunąć szum przetwornika ADC.
2. Stojący wentylator rusza, gdy temperatura osiągnie **setpoint + 1 °C**. Pracujący zatrzymuje się dopiero przy **setpoincie**. Pomiędzy progami zachowuje bieżący stan (histereza).
3. Podczas pracy prędkość rośnie liniowo od minimalnego PWM startu (**150**, zmierzonego dla tego silnika) przy niewielkiej nadwyżce do **255** przy nadwyżce **5 °C** i większej.

Mały silnik DC nie rusza poniżej PWM ≈ 135 i zatrzymuje się przy ≈ 75–80. Minimum 150 daje zapas, dzięki któremu wentylator zawsze rusza.

### Stany systemu

```mermaid
flowchart TD
    R["Nowy odczyt temperatury"] --> N{"Temperatura nieznana?<br/>(3 błędne odczyty z rzędu)"}
    N -- tak --> F["FAULT<br/>dioda fioletowa, wentylator 100%<br/>krótkie piknięcie co 3 s"]
    N -- nie --> A{"Temperatura ≥ setpoint + 5 °C?"}
    A -- tak --> AL["ALARM<br/>dioda czerwona<br/>piknięcie 200 ms co 1 s"]
    A -- nie --> W{"Wentylator pracuje?"}
    W -- tak --> WA["WARN<br/>dioda żółta"]
    W -- nie --> O["OK<br/>dioda zielona"]
```

Kolejność sprawdzania wyznacza priorytet. Awaria czujnika wygrywa zawsze, nawet jeśli ostatnia znana temperatura była bardzo wysoka.

Po włączeniu zasilania temperatura nie jest jeszcze znana, więc system przez ok. 2 sekundy jest w stanie `FAULT`: fioletowa dioda, jedno piknięcie i wentylator na 100%. Działa to jak autotest diody, buzzera i wentylatora przed pierwszym odczytem.

### Tryby

```mermaid
stateDiagram-v2
    [*] --> AUTO
    AUTO --> MANUAL: OK (zachowuje bieżącą prędkość)
    MANUAL --> AUTO: OK
```

- Sterownik zawsze startuje w trybie **AUTO**, więc po zaniku zasilania nie wraca do zapomnianej ręcznej prędkości.
- **Przełączanie bezuderzeniowe (bumpless transfer):** wejście w MANUAL przejmuje bieżącą prędkość wentylatora, więc nie ma nagłego zatrzymania ani skoku.
- W trybie MANUAL dioda i buzzer działają dalej. Operator steruje wentylatorem, ale system nie przestaje ostrzegać.

### Potwierdzanie alarmu

Naciśnięcie \* wycisza **bieżący** alarm. Każda zmiana stanu ponownie uzbraja buzzer, więc nowy alarm (albo późniejsza awaria czujnika) zawsze będzie słyszalny. Dioda świeci na czerwono, dopóki problem trwa. To wzorzec kwitowania alarmów znany z paneli operatorskich w automatyce, zamiast przełącznika wyciszenia, o którym łatwo zapomnieć.

### Nieblokujące odmierzanie czasu

W programie nie ma `delay()`. Każde zadanie (czujnik co 2 s, potencjometr co 180 ms, rytm buzzera) sprawdza czas przez `millis()` i od razu oddaje sterowanie, więc pilot, wyświetlacz i wentylator reagują bez opóźnień. Rytm buzzera jest wyliczany z tego, jak długo trwa bieżący stan:

```cpp
(now - stateChangedAt) % period < onTime
```

### Sygnał PWM

Zarejestrowany analizatorem stanów logicznych w Wokwi na pinie D9 i oglądany w PulseView. Okres wynosi ok. 2 ms (≈ 490 Hz), a zmienia się tylko wypełnienie:

| 59% (PWM 150): stan wysoki ≈ 1,2 ms | 89%: stan wysoki ≈ 1,8 ms |
|---|---|
| ![PWM 59%](docs/images/pwm-59.png) | ![PWM 89%](docs/images/pwm-89.png) |

---

## Architektura oprogramowania

```
smart-fan-controller/
├── include/
│   └── config.h            # piny, LCD, czasy, kody pilota, przełączniki SIMULATION
├── lib/control/            # czysta logika, bez zależności od Arduino
│   ├── control.h
│   └── control.cpp
├── src/
│   ├── main.cpp            # stan, setup(), loop(), łączenie modułów
│   ├── fan.h / .cpp        # sterownik L293D
│   ├── status_led.h / .cpp # dioda RGB
│   ├── buzzer.h / .cpp     # buzzer
│   ├── display.h / .cpp    # LCD (obiekt lcd jest prywatny dla modułu)
│   └── ir_remote.h / .cpp  # odbiornik IR, mapowanie przycisków, filtr powtórzeń
├── test/test_control/      # testy jednostkowe (Unity)
├── .github/workflows/ci.yml
├── diagram.json            # schemat dla Wokwi
├── wokwi.toml
└── platformio.ini
```

Zasady, według których zbudowany jest projekt:

- **Logika jest oddzielona od sprzętu.** `lib/control` zawiera czyste funkcje (`calculateFanPwm`, `determineState`, `isBuzzerOn`, `stepManualPwm`, `pwmToPercent`, `stateName`). Dołączają tylko `<stdint.h>` i `<math.h>`, więc kompilują się i działają na PC. Właśnie to umożliwia testy jednostkowe.
- **Moduły sprzętowe wykonują polecenia.** `fan`, `status_led`, `buzzer` i `display` ukrywają piny i biblioteki za prostym API (`fanSetPwm()`, `ledShowState()`, `buzzerSet()`, `displayTemperature()` …). Decyzje zapadają w `main.cpp`.
- **Jedno źródło prawdy.** Wentylatorem steruje wyłącznie `updateFan()`, a stan zmienia wyłącznie `updateStatus()`.
- **Jeden pomiar czasu na obieg pętli.** `millis()` jest odczytywane raz na początku `loop()` i przekazywane do funkcji, które go potrzebują.

---

## Budowanie i wgrywanie

### Wymagania

- [VS Code](https://code.visualstudio.com/) z rozszerzeniem [PlatformIO IDE](https://platformio.org/install/ide?install=vscode)
- Do lokalnych testów jednostkowych: kompilator C++ (`g++`). Na Windowsie np. [MSYS2](https://www.msys2.org/) z pakietem `mingw-w64-ucrt-x86_64-gcc` dodanym do `PATH`.
- Opcjonalnie: [Wokwi dla VS Code](https://docs.wokwi.com/vscode/getting-started)

### Środowiska

| Środowisko | Zastosowanie |
|---|---|
| `uno` (domyślne) | firmware dla prawdziwej płytki |
| `native` | testy jednostkowe na PC |
| `wokwi` | firmware dla symulatora (`uno` + `-DSIMULATION`) |

### Komendy

```bash
git clone https://github.com/Lazur05/smart-fan-controller.git
cd smart-fan-controller

pio run -e uno                 # build
pio run -e uno -t upload       # build i wgranie na płytkę
pio device monitor             # monitor portu szeregowego (115200)

pio test -e native             # testy jednostkowe

pio run -e wokwi               # build dla symulatora,
                               # potem w VS Code: "Wokwi: Start Simulator"
```

Na Windowsie uruchamiaj te komendy w terminalu PlatformIO (`PlatformIO: New Terminal`) albo korzystaj z panelu PlatformIO.

Biblioteki (instalowane automatycznie z `platformio.ini`): LiquidCrystal_I2C, DHT sensor library, Adafruit Unified Sensor, IRremote 5.x.

---

## Testy i CI

Testy jednostkowe w `test/test_control` obejmują całą logikę sterowania, ze szczególnym naciskiem na granice, bo tam zwykle kryją się błędy:

- fail-safe przy nieznanej temperaturze,
- oba progi histerezy, przy pracującym i stojącym wentylatorze,
- minimalna i maksymalna prędkość, w tym brak przepełnienia `uint8_t`,
- priorytety stanów (`FAULT` wygrywa ze wszystkim),
- rytmy buzzera dokładnie na granicach włączenia i wyłączenia oraz na początku kolejnego cyklu,
- ręczne stopnie prędkości (z 0 do minimum, z minimum do 0, bez „zawijania” wartości),
- przeliczanie PWM na procenty.

```
22 Tests 0 Failures 0 Ignored
OK
```

GitHub Actions uruchamia się przy każdym pushu i pull requeście do `main`:

1. testy jednostkowe (`pio test -e native`),
2. build firmware dla płytki (`pio run -e uno`), a plik `firmware.hex` jest zapisywany jako artefakt,
3. build firmware dla symulatora (`pio run -e wokwi`), dzięki czemu obie gałęzie przełączników `SIMULATION` zawsze się kompilują.

---

## Konfiguracja

Ustawienia sprzętowe są w `include/config.h`, a parametry sterowania w `lib/control/control.h`.

| Stała | Wartość | Znaczenie |
|---|---|---|
| `SETPOINT_MIN_C` / `SETPOINT_MAX_C` | 20 / 35 | zakres setpointu (°C) |
| `FAN_HYSTERESIS_C` | 1.0 | wentylator rusza przy setpoincie + ta wartość |
| `FAN_FULL_SPEED_DELTA_C` | 5.0 | nadwyżka temperatury dla 100% prędkości |
| `FAN_PWM_MIN` | 150 | najniższe PWM, przy którym silnik pewnie rusza |
| `FAN_MANUAL_STEP` | 26 | krok w trybie ręcznym (≈ 10%) |
| `ALARM_DELTA_C` | 5.0 | próg alarmu ponad setpointem |
| `TEMP_MAX_ERRORS` | 3 | liczba błędnych odczytów przed `FAULT` |
| `DHT_INTERVAL_MS` | 2000 | odstęp między odczytami czujnika |
| `POT_INTERVAL_MS` | 180 | odstęp między odczytami potencjometru |
| `RGB_COMMON_ANODE` | false | `true` dla diody ze wspólną anodą |
| `IR_CMD_*` | | kody pilota; dla innego pilota odczytaj je przykładowym programem z biblioteki IRremote |

---

## Rozwiązywanie problemów

Prawdziwe problemy, które pojawiły się podczas budowy projektu.

| Objaw | Przyczyna | Rozwiązanie |
|---|---|---|
| DHT11 pokazuje 333 °C / 3724 % | zły `DHT_TYPE` | ustaw `DHT11` (albo `DHT22`) zgodnie z czujnikiem |
| Czujnik jest odczytywany wiele razy na sekundę | odstęp czasu zapisany jako `uint8_t` (2000 zawija się do 208) | czasy zawsze jako `uint32_t` |
| Arduino się resetuje, laptop „odłącza” USB | zwarcie 5 V z GND (dwa przewody w tej samej kolumnie płytki) | jedna kolumna = jeden sygnał |
| Potencjometr daje losowe odczyty | płaskie blaszki potencjometru panelowego słabo stykają w płytce | podłączyć go przewodami z końcówką żeńską |
| LCD jest blady przy zasilaniu z MB102 | logika zasilana z zasilania silnika | zasilać logikę z pinu 5 V Arduino |
| Dioda MB102 świeci przy samym USB | L293D wpięty odwrotnie | wycięcie musi wskazywać pin 1 |
| Dioda MB102 lekko świeci (~3,8 V na szynie silnika) przy samym USB, okablowanie poprawne | przeciek z IN1 przez stopień wyjściowy L293D do niezasilonego VCC2 | IN1 = LOW przy PWM 0 (zrobione w `fanSetPwm()`) |
| LCD przygasa tym mocniej, im szybciej kręci się wentylator; 5 V Arduino spada do 4,5 V | prąd silnika (~700 mA) płynął przez zasilanie Arduino po błędzie w okablowaniu | przebudowa sekcji L293D i sprawdzenie testem ciągłości |
| Wentylator zwalnia przy 100%, odbiornik IR przestaje działać, stabilizator na MB102 parzy | liniowy stabilizator AMS1117 zamienia (9,3 − 5) V × ~0,5 A ≈ 2 W na ciepło i włącza ochronę termiczną; szyna silnika spada poniżej 4 V | zasilać silnik bezpośrednio z 5 V (przetwornica buck albo USB 5 V), a nie przez stabilizator liniowy |
| `no instance of overloaded function IRrecv::begin` | IRremote 5.0 usunął `begin(pin, bool)` | użyć `IrReceiver.begin(pin)` |
| `multiple definition of ...` podczas linkowania | zmienna zdefiniowana w nagłówku dołączanym w dwóch plikach `.cpp` | w nagłówkach tylko deklaracje |
| Build `uno` nie przechodzi, a `wokwi` tak | `#define DHT_TYPE DHT11;`: średnik staje się częścią makra | bez średnika po `#define`; budować wszystkie środowiska w CI |
| Komenda `pio` nie działa w terminalu (Windows) | PlatformIO nie jest w `PATH` | użyć terminala PlatformIO |

---

## Znane ograniczenia

- **Zasilanie silnika.** Przy zasilaczu 9 V liniowy stabilizator na MB102 przegrzewa się, gdy wentylator długo pracuje na 100%. Planowane rozwiązanie to przetwornica buck ustawiona na 5 V dla silnika (zobacz [Plany rozwoju](#plany-rozwoju)).
- **IR podczas odczytu czujnika.** Biblioteka DHT co 2 sekundy na kilka milisekund wyłącza przerwania, więc pojedyncze naciśnięcie pilota może czasem zostać zgubione. Ponowne naciśnięcie działa.
- **Dokładność DHT11** to ok. ±2 °C, dlatego histereza ma 1 °C, a nie mniej.
- **Straty na L293D.** Sterownik traci ok. 1,5–2,5 V i się nagrzewa, więc silnik nigdy nie dostaje pełnych 5 V.

---

## Plany rozwoju

- [ ] Przetwornica buck (LM2596) do zasilania silnika
- [ ] Kondensator ceramiczny 100 nF na zaciskach silnika, filtr RC na zasilaniu odbiornika IR
- [ ] Histereza alarmu (deadband), żeby stan nie migotał między `ALARM` a `WARN` na progu
- [ ] Kick-start silnika: pełna moc przez ~200 ms przy starcie, potem niższa prędkość minimalna
- [ ] Zamiana L293D na sterownik MOSFET (np. TB6612FNG) z mniejszymi stratami
- [ ] Automatyczne testy symulacji w Wokwi CI

---

## Historia wersji

| Wersja | Zmiany |
|---|---|
| `v0.1` | LCD, DHT11, setpoint z potencjometru |
| `v0.2` | sterowanie wentylatorem przez L293D i PWM, fail-safe czujnika |
| `v0.3` | histereza, dioda statusu RGB, buzzer, maszyna stanów |
| `v1.0` | moduły, testy jednostkowe, CI, pilot IR (AUTO/MANUAL, potwierdzanie alarmu), symulacja Wokwi |

---

## Licencja

[MIT](LICENSE)
