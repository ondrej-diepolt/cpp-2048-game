# 2048 Hra

**Autor:** Ondřej Diepolt 
**Předmět:** B6B36PCC - Programování v C/C++  
**Semestrální práce**  
**Git commit:** ``

---

## 1. Popis projektu

Projekt se zaměřuje na implemetaci známé hry 2048 v jazyce C++ a byl vypracován v rámci předmětu B6B36PCC na Fakultě elektrotechnické ČVUT.

### 1.1 Cíl hry
Hráč pohybuje políčky na herní desce o velikosti 4×4 doprava, doleva, nahoru nebo dolů.
Při každém tahu se všechna políčka posouvají v daném směru a políčka se stejnou hodnotou se slučují do jednoho s dvojnásobnou hodnotou.
Cílem je dosáhnout políčka s hodnotou **2048**.

### 1.2 Architektura
Hra využívá návrhový vzor **Model-View-Controller (MVC)**:
- **Model** (`Board`) - reprezentuje herní desku, uchovává stav hry a implementuje herní logiku
- **View** (`View`) - zodpovídá za vykreslování herního stavu do konzole
- **Controller** (`GameController`) - řídí průběh hry a zpracovává vstupy od hráče

### 1.3 Technologie
- Jazyk: **C++20**
- Build systém: **CMake**
- Testovací framework: **Catch2** (v3.4.0)

---

## 2. Řešené algoritmy

### 2.1 Algoritmus pohybu

Pohyb políček ve hře 2048 je implementován pomocí **rotace herní desky** a základního pohybu doprava. Tento přístup redukuje čtyři směry pohybu (nahoru, dolů, doleva, doprava) na jednu základní operaci.

**Princip:**
- Všechny směry pohybu se převádějí na pohyb doprava pomocí rotací
- **UP** (nahoru): otočit desku o 90° doprava → posun doprava → otočit zpět o 90° doleva
- **DOWN** (dolů): otočit desku o 90° doleva → posun doprava → otočit zpět o 90° doprava
- **LEFT** (doleva): otočit desku o 180° → posun doprava → otočit zpět o 180°
- **RIGHT** (doprava): přímo posun doprava (bez rotace)

**Implementace rotace:**
```cpp
// Rotace po směru hodinových ručiček
void Board::rotateClockwise() {
    temp[j][SIZE - 1 - i] = grid[i][j];
}

// Rotace proti směru hodinových ručiček
void Board::rotateCounterClockwise() {
    temp[SIZE - 1 - j][i] = grid[i][j];
}
```

### 2.2 Algoritmus slučování (merge)

Pohyb doprava se skládá ze tří kroků:
1. **Komprese** - posun všech nenulových hodnot doprava
2. **Slučování** - spojení sousedních políček se stejnou hodnotou
3. **Opětovná komprese** - zaplnění mezer vzniklých slučováním

**Krok 1 - Komprese doprava (`compressRight`):**
- Projde každý řádek zprava doleva
- Nenulové hodnoty přesune na pravý okraj
- Zachovává pořadí políček

**Krok 2 - Slučování (`mergeRight`):**
- Projde každý řádek zprava doleva
- Pokud jsou dvě sousední políčka stejná, sloučí je
- Sloučené políčko má dvojnásobnou hodnotu
- Přidá hodnotu sloučeného políčka ke skóre
- Kontroluje dosažení hodnoty 2048 (výhra)

**Krok 3 - Opětovná komprese:**
- Po slučování mohou vzniknout mezery (nuly)
- Opětovná komprese posune hodnoty znovu doprava

**Příklad na jednom konkrétním řádku (moveRight):**
z
Vstup:        [2, 0, 2, 4]
Komprese:     [0, 2, 2, 4]
Slučování:    [0, 0, 4, 4]  (skóre +2)
Komprese:     [0, 0, 4, 4]

### 2.3 Detekce konce hry

Hra končí, buď vítězstvím(na Board je číslo 2048) když není možné provést žádný platný tah. 

Algoritmus `isGameOver()` kontroluje:

1. **Existence prázdných políček** - pokud existuje políčko s hodnotou 0, hra pokračuje
2. **Možnost horizontálního slučování** - kontrola sousedních políček v řádcích
3. **Možnost vertikálního slučování** - kontrola sousedních políček ve sloupcích

Hra končí prohrou pouze pokud:
- Deska je plně zaplněná (žádné nuly)
- **A zároveň** není možné sloučit žádné dva sousední políčka(žádný tah není možný)

### 2.4 Generování náhodných políček

Po každém platném tahu (kdy se stav desky změní) se na náhodné volné políčko přidá nové číslo. Nové políčko se **nepřidává**, pokud se deska nezměnila (při pokusu o tah, který není možný).

**Algoritmus `getRandomFreeTile()`:**
1. Projde celou herní desku (4×4 = 16 políček)
2. Do vektoru `freeTiles` uloží souřadnice všech volných políček (hodnota == 0)
3. Vygeneruje náhodný index v rozsahu 0 až (počet volných políček - 1)
4. Vrátí souřadnice náhodně vybraného volného políčka

**Algoritmus `addRandomTile()`:**
1. Zavolá `getRandomFreeTile()` pro získání náhodné souřadnice
2. Vygeneruje náhodné číslo v rozsahu 0-9
3. S pravděpodobností **90%** (hodnoty 0-8) vloží hodnotu **2**
4. S pravděpodobností **10%** (hodnota 9) vloží hodnotu **4**


**Detekce změny desky:**
V metodě `move()` se stav desky před a po pohybu porovná pomocí `std::memcmp()`. Nové políčko se přidá pouze pokud se stav změnil:
```cpp
if (std::memcmp(temp, grid, sizeof(temp)) != 0) {
    addRandomTile();
}
```

**Generátor náhodných čísel:**
- Využívá `std::mt19937` (Mersenne Twister) - kvalitní pseudonáhodný generátor
- Inicializován pomocí `std::random_device` pro nedeterministickou seed hodnotu
- Distribuce `std::uniform_int_distribution` zajišťuje rovnoměrné rozložení

---
## 3. Implementace

### 3.1 Architektura aplikace

Aplikace je rozdělena do tří hlavních modulů podle vzoru MVC:
```
CPP_2048/
├── src/
│   ├── main.cpp
│   ├── model/
│   │   ├── Board.h                 # Hlavička 
│   │   └── Board.cpp               # Implementace herní logiky
│   ├── view/
│   │   ├── View.h
│   │   └── View.cpp                # Vykreslování do konzole
│   └── controller/
│       ├── GameController.h
│       └── GameController.cpp      # Řízení hry
└── tests/
    ├── test_board.cpp              # Unit testy
    ├── catch.hpp                   # Catch2 framework
    └── catch.cpp
```

**Tok dat:**
1. `GameController` čte vstup od hráče
2. Volá metody `Board` pro změnu stavu
3. `View` vykresluje aktuální stav `Board`

### 3.2 Třída `Board` (Model)

**Účel:** Reprezentuje herní desku a obsahuje veškerou herní logiku.

**Soukromé atributy:**
- `int grid[SIZE][SIZE]` - 2D pole reprezentující herní desku (4×4)
- `int score` - aktuální skóre hráče
- `bool gameWon` - flag indikující dosažení hodnoty 2048
- `std::random_device rd` - zdroj náhodnosti pro inicializaci generátoru
- `std::mt19937 gen` - Mersenne Twister generátor náhodných čísel

**Veřejné metody - Herní logika:**
- `void move(Direction dir)` - Provede tah v daném směru (viz algoritmus 2.1)
- `bool isGameOver() const` - Detekuje konec hry (viz algoritmus 2.3)
- `bool isGameWon() const` - Vrací true pokud bylo dosaženo 2048

**Veřejné metody - Přístup k datům:**
- `int getCell(int row, int col) const` - Vrátí hodnotu políčka na pozici [row, col]
- `int getScore() const` - Vrátí aktuální skóre
- `int getSize() const` - Vrátí velikost desky (konstanta 4)

**Soukromé pomocné metody:**
- `void moveRight()` - Základní pohyb doprava (viz algoritmus 2.2)
- `void compressRight()` - Komprese políček doprava
- `void mergeRight()` - Sloučení stejných hodnot
- `void rotateClockwise()` - Rotace desky o 90° po směru hodinových ručiček
- `void rotateCounterClockwise()` - Rotace desky o 90° proti směru
- `void addRandomTile()` - Přidá náhodné políčko (2 nebo 4)
- `std::pair<int,int> getRandomFreeTile()` - Najde náhodné volné políčko (viz algoritmus 2.4)
- `int getRandomNumber(int max)` - Generuje náhodné číslo v rozsahu [0, max]

**Testovací metody:**
- `void setCell(int row, int col, int value)` - Nastaví hodnotu políčka (pouze pro testy)
- `void setGrid(int newGrid[4][4])` - Nastaví celou desku (pouze pro testy)
- `void clearGrid()` - Vymaže desku (pouze pro testy)

### 3.3 Třída `View` (View)

**Účel:** Zodpovídá za vykreslování herního stavu do konzole.

**Veřejné metody:**
- `void render(const Board& board) const` - Vykreslí aktuální stav herní desky
  - Dynamicky vypočítává šířku políček podle největší hodnoty
  - Používá ASCII znaky pro ohraničení (`-`, `|`)
  
- `void gameStart() const` - Zobrazí úvodní ASCII art s názvem hry (logo "2048")

- `void gameOver() const` - Zobrazí ASCII art "Game Over" při prohře

- `void invalidInput() const` - Zobrazí chybovou zprávu při neplatném vstupu

### 3.4 Třída `GameController` (Controller)

**Účel:** Řídí hlavní herní smyčku a zpracovává vstupy od hráče.

**Soukromé atributy:**
- `Board board` - Instance herní desky
- `View view` - Instance zobrazovací vrstvy
- `bool running` - Flag určující, zda hra běží

**Veřejné metody:**
- `void run()` - Hlavní herní smyčka:
  1. Zobrazí uvítací obrazovku
  2. Opakovaně vykresluje stav a čte vstupy
  3. Kontroluje výhru/prohru
  4. Ukončí hru při splnění podmínek

- `void handleInput()` - Zpracování vstupu od hráče:
  - `W/w` - pohyb nahoru
  - `S/s` - pohyb dolů
  - `A/a` - pohyb doleva
  - `D/d` - pohyb doprava
  - `Q/q` - ukončení hry
  - Ostatní - zobrazí chybovou zprávu

---

## 4. Kompilace a spuštění

### 4.1 Požadavky

- **C++20 kompilátor** (GCC, Clang, MSVC nebo jiný)
- **CMake** verze 3.0 nebo vyšší
- **UTF-8 terminál** - program používá Unicode box-drawing znaky pro vykreslování

**Poznámka:** Program NENÍ implementován v raw módu z důvodu omezení zadání - nelze používat nepřenosné knihovny (POSIX). Proto je nutné po každém tahu stisknout **ENTER**.

**Poznámka pro Windows:** Program byl vyvíjen pro Unix/Linux prostředí. Pro spuštění na Windows je doporučeno použít **WSL (Windows Subsystem for Linux)**, protože nativní Windows CMD/PowerShell nemusí správně zobrazovat použité Unicode znaky.

### 4.2 Kompilace
```bash
mkdir build
cd build
cmake ..
make      # Na Windows: cmake --build .
```

### 4.3 Spuštění hry
```bash
# Spuštění hry
./CPP_2048

# Zobrazení nápovědy
./CPP_2048 --help
```

### 4.4 Spuštění testů
```bash
./run_tests
```

---

## 5. Argumenty programu

### `--help` nebo `-h`
Zobrazí nápovědu s ovládáním hry a popisem pravidel.

**Použití:**
```bash
./CPP_2048 --help
```

**Výstup:**
```
2048 Game
Merge block with same value using movement controls
Win by achieving block with value 2048
Controls:
  W/w - Move up
  S/s - Move down
  A/a - Move left
  D/d - Move right
  Q/q - Quit game
```

---

## 6. Ovládání aplikace

Hra není dělána v RAW módu z důvodů limitace zadání práce, kde je výslovně řečeno: 
"Nepoužívá váš kód nepřenosné knihovny (Například POSIX, Win32, filesystem)"

### 6.1 Herní ovládání

Po spuštění programu se zobrazí úvodní logo a prázdná herní deska s dvěma náhodnými políčky (2 nebo 4).

**Ovládací klávesy:**
- `W` / `w` - Pohyb nahoru
- `S` / `s` - Pohyb dolů
- `A` / `a` - Pohyb doleva
- `D` / `d` - Pohyb doprava
- `Q` / `q` - Ukončení hry

**Po každém zadání klávesy musíte stisknout ENTER.**

### 6.2 Herní pravidla

#### Cíl hry
Dosáhnout políčka s hodnotou **2048**.

#### Základní pravidla

1. **Pohyb políček:**
   - Při každém tahu se všechna políčka posouvají v daném směru až na okraj desky
   - Políčka se posouvají co nejdál, dokud nenarazí na okraj nebo jiné políčko

2. **Slučování:**
   - Pokud se při pohybu setkají dvě políčka **se stejnou hodnotou**, sloučí se do jednoho
   - Sloučené políčko má **dvojnásobnou hodnotu** (např. 2 + 2 = 4)
   - Při každém sloučení se **přičítá skóre** (hodnota sloučeného políčka)
   - V jednom tahu se každé políčko může sloučit **pouze jednou**

3. **Nové políčko:**
   - Po každém **platném tahu** (kdy se deska změní) se přidá nové náhodné políčko
   - 90% šance na hodnotu **2**
   - 10% šance na hodnotu **4**
   - Pokud tah není možný (deska se nezmění), nové políčko se nepřidá

4. **Konec hry:**
   - **Výhra:** Dosažení políčka s hodnotou 2048
   - **Prohra:** Deska je plná a není možné provést žádný platný tah (žádné slučování není možné)

#### Příklad hry
```
Počáteční stav:
|  2 |  0 |  0 |  0 |
|  0 |  0 |  0 |  0 |
|  0 |  0 |  0 |  0 |
|  2 |  0 |  0 |  0 |

Po pohybu nahoru (W):
|  4 |  0 |  0 |  0 |    (2+2 sloučeno, skóre +2)
|  0 |  0 |  0 |  0 |
|  0 |  0 |  2 |  0 |    (přidáno náhodné políčko)
|  0 |  0 |  0 |  0 |

Po pohybu doprava (D):
|  0 |  0 |  0 |  4 |
|  0 |  0 |  0 |  0 |
|  0 |  0 |  0 |  2 |
|  0 |  0 |  2 |  0 |    (přidáno náhodné políčko)
```

### 6.3 Tipy pro hráče

- Snažte se udržovat vysoké hodnoty v jednom rohu desky
- Je důležité soustředit se hlavně na spojování nejmenších dílů
- Plánovejte několik tahů dopředu, aby na Boardu vždy bylo co nejméně vyšších políček, která nemohou být ihned spojená

## 7. Testování

### 7.1 Přístup k testování
Program je testován pomocí **Catch2 frameworku** pro unit testy. Testy pokrývají základní funkčnost třídy `Board` a ověřují správnost implementovaných algoritmů.

Všechny testy jsou spustitelné příkazem:
```bash
./run_tests
```

**Poznámka:** Vzhledem k náhodnému generování políček ve hře 2048 nejsou použity deterministické testovací vstupy, ale unit testy na kontrolovaných stavech desky.

### 7.2 Popis testů

Program obsahuje **10 automatických testů**, které ověřují následující funkčnost:

#### 1. Board initialization
- Ověřuje správnou inicializaci: velikost 4×4, skóre = 0, flag výhry = false
- Kontroluje přítomnost přesně 2 náhodných políček na začátku hry

#### 2. Rotate clockwise
- Testuje rotaci desky o 90° po směru hodinových ručiček
- Ověřuje správné přemapování pozic podle vzorce `temp[j][SIZE-1-i] = grid[i][j]`

#### 3. Compress right
- Testuje posun nenulových hodnot doprava bez slučování
- Vstup: `[2, 0, 0, 4]` → Výstup: `[0, 0, 2, 4]`

#### 4. Merge right - same values
- Testuje slučování sousedních stejných hodnot
- Vstup: `[0, 0, 2, 2]` → Výstup: `[0, 0, 0, 4]`
- Ověřuje správné přičtení skóre (+2 body)

#### 5. Game won when 2048 reached
- Testuje detekci výhry při dosažení hodnoty 2048
- Vstup: `[0, 0, 1024, 1024]` → Po sloučení: flag `gameWon = true`

#### 6. Game over - full board, no moves
- Testuje detekci prohry na plné desce
- Používá šachovnicový vzor (2,4,2,4...), který znemožňuje jakékoliv sloučení

#### 7. Game not over - moves available
- **Sekce A:** Hra pokračuje, pokud existuje prázdné políčko
- **Sekce B:** Hra pokračuje, pokud lze sloučit sousední políčka

#### 8. Complete move operation - UP
- Testuje kompletní pohyb nahoru včetně rotace, komprese a slučování
- Ověřuje správné sloučení políček ve sloupcích

#### 9. Complete move operation - DOWN
- Testuje kompletní pohyb dolů
- Ověřuje správné chování při složitějších konfiguracích (více sloučení)

#### 10. Move adds tile only when board changes
- **Sekce A:** Nové políčko se přidá, pokud se deska změní
- **Sekce B:** Nové políčko se NEPŘIDÁ, pokud se deska nezmění (neplatný tah)

### 7.3 Výsledky testování

**Unit testy:**
```
All tests passed (10 test cases)
```

**Pokrytí:**
- ✓ Inicializace a základní operace
- ✓ Rotace a transformace desky
- ✓ Komprese a slučování políček
- ✓ Detekce výhry/prohry
- ✓ Validace tahů

**Kontrola paměti (Valgrind):**
```bash
valgrind --leak-check=full ./CPP_2048
```
**Výsledek:**
```
All heap blocks were freed -- no leaks are possible
ERROR SUMMARY: 0 errors from 0 contexts
```
✓ Žádné memory leaky



## 8. Známé problémy a omezení

### 8.1 Raw mód
Program **není implementován v raw módu** terminálu z důvodu omezení zadání (nelze používat knihovny POSIX, Win32). Proto je nutné po každém tahu potvrdit vstup klávesou **ENTER**, což mírně snižuje plynulost hry.

**Možné řešení:** V budoucnu by bylo možné implementovat raw mód pro Unix systémy jako volitelnou funkci přes podmíněnou kompilaci.

### 8.2 Testování na Windows
Program byl primárně vyvíjen a testován na **Unix/Linux** systému. I když využívá pouze standardní C++ knihovny, důkladné testování na Windows nebylo provedeno.

### 8.3 Možná vylepšení
- **Barevné políčka** - různé barvy pro různé hodnoty (např. pomocí ANSI escape sekvencí)
- **Historie tahů** - možnost vrátit více tahů zpět (undo)
- **Uložení hry** - ukládání a načítání rozehrané hry ze souboru
---

## 9. Použité zdroje

[1] Dokumentace C++ Standard Library - https://en.cppreference.com/  
[2] Catch2 dokumentace - https://github.com/catchorg/Catch2  
[3] CMake dokumentace - https://cmake.org/documentation/  
[4] 2048 - pravidla hry - https://en.wikipedia.org/wiki/2048_(video_game)

---

## Licence

Tento projekt je vytvořen jako semestrální práce pro předmět B6B36PCC na FEL ČVUT.