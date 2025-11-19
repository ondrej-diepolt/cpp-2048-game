# 2048 Hra

**Autor:** Ondřej Diepolt 
**Předmět:** B6B36PCC - Programování v C/C++  
**Semestrální práce**  
**Git commit:** ``

---

## 1. Popis projektu

Projekt se zaměřuje na implemetaci známé hry 2048 v jazyce C++ a byl vypracován v rámci předmětu B6B36PCC na Fakultě elektrotechnické ČVUT.


---

## 2. Řešené algoritmy

### 2.1 Algoritmus pohybu

### 2.2 Algoritmus slučování (merge)

### 2.3 Detekce konce hry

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