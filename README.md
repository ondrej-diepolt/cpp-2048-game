# 2048 Hra

**Autor:** Ondřej Diepolt 
**Předmět:** B6B36PCC - Programování v C/C++  
**Semestrální práce**  
**Git commit:** ``

---

## 1. Popis projektu

Projekt se zaměřuje na implemetaci známé hry 2048 v jazyce C++ a byl vypracován v rámci předmětu B6B36PCC na Fakultě elektrotechnické ČVUT.

### 1.1 Cíl hry
Hráč pohybuje políčky na herní desce o velikosti 4×4 doprava, doleva nahoru nebo dolů.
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
```
Vstup:        [2, 0, 2, 4]
Komprese:     [0, 2, 2, 4]
Slučování:    [0, 0, 4, 4]  (skóre +2)
Komprese:     [0, 0, 4, 4]
```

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

---

## 3. Implementace

### 3.1 Architektura aplikace

### 3.2 Třída `Board`
**Účel:**

**Hlavní atributy:**
- `grid[SIZE][SIZE]` - herní pole
- `score` - skóre hráče
- `gameWon` - flag pro výhru

**Hlavní metody:**
- `move(Direction dir)` - [popis]
- `moveRight()` - [popis]
- `rotateClockwise()` - [popis]
- `mergeRight()` - [popis]
- `isGameOver()` - [popis]

### 3.3 Třída `View`
**Účel:**

**Hlavní metody:**
- `render(const Board& board)` - [popis]
- `gameStart()` - [popis]
- `gameOver()` - [popis]

### 3.4 Třída `GameController`
**Účel:**

**Hlavní metody:**
- `run()` - 
- `handleInput()` - [

---

## 4. Kompilace a spuštění

### 4.1 Požadavky

### 4.2 Kompilace
```bash
mkdir build
cd build
cmake ..
make
```

### 4.3 Spuštění
```bash
# Spuštění hry
./CPP_2048

# Zobrazení nápovědy
./CPP_2048 --help
```

### 4.4 Kompilace a spuštění testů
```bash
cd build
make run_tests
./run_tests
```

---

## 5. Argumenty programu

### `--help` nebo `-h`
Zobrazí nápovědu s ovládáním hry a popisem pravidel.

**Příklad:**
```bash
./CPP_2048 --help
```

---

## 6. Ovládání aplikace

Hra není dělána v RAW módu z důvodů limitace zadání práce, kde je výslovně řečeno: 
"Nepoužívá váš kód nepřenosné knihovny (Například POSIX, Win32, filesystem)"
### Herní ovládání
- `W` / `w` - Pohyb nahoru
- `S` / `s` - Pohyb dolů
- `A` / `a` - Pohyb doleva
- `D` / `d` - Pohyb doprava
- `Q` / `q` - Ukončení hry

### Herní pravidla

## 7. Testování

### 7.1 Přístup k testování
Program je testován pomocí **Catch2 frameworku** pro unit testy. Testy pokrývají základní funkčnost třídy `Board`.

### 7.2 Seznam testů

1. **Board initialization** - Test inicializace herní desky
   - Ověřuje správnou velikost boardu, počáteční skóre a 2 náhodné políčka

2. **Rotate clockwise** - Test rotace po směru hodinových ručiček

3. **Compress right** - Test komprese políček doprava

4. **Merge right** - Test slučování stejných hodnot

5. **Game won when 2048 reached** - Test výherní kondice

6. **Game over - full board, no moves** - Test prohry

7. **Game not over - moves available** - Test kdy hra není u konce

8. **Complete move operation - UP** - Test celého pohybu nahoru

9. **Complete move operation - DOWN** - Test celého pohybu dolů

10. **Move adds tile only when board changes** - Test přidání políčka

### 7.3 Výsledky testování

```
**Memory leak check (Valgrind):**
```bash
valgrind --leak-check=full ./CPP_2048
```
Výsledek: no memory leaks



## 8. Známé problémy a omezení


---

## 9. Použité zdroje

[1] Dokumentace C++ Standard Library - https://en.cppreference.com/  
[2] Catch2 dokumentace - https://github.com/catchorg/Catch2  
[3] CMake dokumentace - https://cmake.org/documentation/  
[4] 2048 - pravidla hry - https://en.wikipedia.org/wiki/2048_(video_game)

---

## Licence

Tento projekt je vytvořen jako semestrální práce pro předmět B6B36PCC na FEL ČVUT.