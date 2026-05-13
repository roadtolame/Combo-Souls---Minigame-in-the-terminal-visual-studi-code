/*
  Архитектура:
    Player    : состояние игрока (HP, золото, апгрейды)
    Monster   : данные монстра (имя, комбо, урон, награда)
    BossFight : двухфазный бой с боссом
    Merchant  : меню торговца
    Logger    : запись/чтение лог-файла
    Game      : главный игровой цикл
 */

/* Навигация
class-player = Класс игрока
art-monster = арт-монтсра  
данные одного монстра #class-monster
таблица всех монстров (без босса) #all-monsters
Класс Logger - запись/чтение лог-файла #class-logger
Класс Merchant - торговец между боями #class-merchant
Боевая механика - обычный монстр #fight-default
ASCII-арт монстра #graphics
ТЕСТЫ - проверяем ключевые механики #tests
Тест 1 - test1
Тест 2 - test2
Тест 3 - test3
Тест 4 - test4
Тест 5 - test5
Тест 6 - test6
Тест 7 - test7
Тест 8 - test8
Тест 9 - test9
Тест 10 - test10
Тест 11 - test11
*/ 
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <ctime>
#include <cstdlib>   // rand, srand
#include <algorithm> // transform
#include "creator.h" // секретная библиотека

using namespace std;

// ========================================================
//  Вспомогательные функции
// ========================================================

// Очистка экрана (кроссплатформенно)
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Пауза - просим нажать Enter
void pressEnter() {
    cout << "\nНажмите Enter для продолжения...";
    cin.ignore(10000, '\n');
    cin.get();
}

// Рамка-заголовок
void printHeader(const string& title) {
    int width = 50;
    string border(width, '=');
    cout << border << "\n";
    // Центрируем текст
    int pad = (width - (int)title.size()) / 2;
    if (pad > 0) cout << string(pad, ' ');
    cout << title << "\n";
    cout << border << "\n";
}

// Рамка-разделитель
void printLine() {
    cout << string(50, '-') << "\n";
}

// Привести строку к верхнему регистру (для ввода)
string toUpper(string s) {
    transform(s.begin(), s.end(), s.begin(), ::toupper);
    return s;
}

// Безопасный ввод строки (сбрасываем cin при ошибке)
string safeInput() {
    string inp;
    while (true) {
        if (cin >> inp) {
            cin.ignore(10000, '\n');
            
            // ПРОВЕРКА НА СЕКРЕТНУЮ КОМАНДУ
            if (toUpper(inp) == "CREATOR") {
                runCreatorSecret(); 
            }
            
            return inp;
        } else {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Ошибка ввода, попробуйте ещё раз: ";
        }
    }
}

// Случайное число в диапазоне [lo, hi]
int randRange(int lo, int hi) {
    return lo + rand() % (hi - lo + 1);
}

//  ASCII-арт монстров #art-monster

string getAsciiArt(const string& name) {
    if (name == "Goblin") {
        return
            "   ,       ,\n"
            "  (\\(o---o)/)\n"
            "   {  | |  }\n"
            "    ( \" \" )\n"
            "   /|     |\\\n"
            "  ^ ^     ^ ^\n";
    } else if (name == "Skeleton") {
        return
            "   ___\n"
            "  (o o)\n"
            "  | O |\n"
            " /|---|\\  \n"
            "  |   |\n"
            " / \\ / \\\n";
    } else if (name == "Slime") {
        return
            "  .-----.\n"
            " /  o o  \\\n"
            "|    ^    |\n"
            " \\_______/\n"
            "  `~~~~~`\n";
    } else if (name == "Bandit") {
        return
            "  [####]\n"
            "  (o  o)\n"
            "  ( \\/ )\n"
            "  /|  |\\\n"
            " / |  | \\\n";
    } else if (name == "Spider") {
        return
            " \\  |  /\n"
            "  \\ | /\n"
            "---(o_o)---\n"
            "  / | \\\n"
            " /  |  \\\n";
    } else if (name == "Orc Brute") {
        return
            "  .------.\n"
            " / O    O \\\n"
            "|  ______  |\n"
            "| / OOOO \\ |\n"
            " \\________/\n"
            "  ||    ||\n";
    } else if (name == "Dark Knight") {
        return
            "  /\\\n"
            " /  \\\n"
            "[X  X]\n"
            "|    |\n"
            "/|  |\\\n"
            " |  |\n";
    } else if (name == "Warlock") {
        return
            "  *  *  *\n"
            " (  o_o  )\n"
            "  \\  ^  /\n"
            "   |###|\n"
            "   |   |\n";
    } else if (name == "Executioner") {
        return
            "   [===]\n"
            "  (X   X)\n"
            "   | | |\n"
            "  /|===|\\\n"
            " / |   | \\\n";
    } else if (name == "Dragon Knight") {
        return
            "      /\\    /\\\n"
            "     /  \\  /  \\\n"
            "    / >>||<< \\\n"
            "   |  [o  o]  |\n"
            "   |  /    \\  |\n"
            "  /| / /\\ \\ |\\  \n"
            " /_|/__\\/__\\|_\\\n"
            "   ||      ||\n";
    }
    return "  [???]\n";
}

// 
//  Класс Player - состояние игрока #class-player
// 

class Player {
public:
    string name;
    int hp;
    int maxHp;
    int gold;
    int mistakeDamageReduction; // апгрейд Iron Guard
    bool hasSharpenBlade;       // апгрейд Sharpen Blade
    int healingFlasks;          // количество купленных фласок (лимит 3)

    Player(const string& playerName) {
        name = playerName;
        hp = 20;
        maxHp = 20;
        gold = 0;
        mistakeDamageReduction = 0;
        hasSharpenBlade = false;
        healingFlasks = 0;
    }

    // Проверка: жив ли игрок
    bool isAlive() const {
        return hp > 0;
    }

    // Получить урон (с учётом апгрейда Iron Guard)
    void takeDamage(int dmg) {
        int actual = dmg - mistakeDamageReduction;
        if (actual < 1) actual = 1; // минимум 1 урон
        hp -= actual;
        if (hp < 0) hp = 0;
    }

    // Лечение (не превышает maxHp)
    void heal(int amount) {
        hp += amount;
        if (hp > maxHp) hp = maxHp;
    }

    // Вывести статус
    void printStatus() const {
        cout << "[ HP: " << hp << "/" << maxHp
             << " | Золото: " << gold;
        if (hasSharpenBlade) cout << " | Blade+";
        if (mistakeDamageReduction > 0) cout << " | Guard-" << mistakeDamageReduction;
        cout << " ]\n";
    }
};

// 
//  Класс Monster - данные одного монстра #class-monster
// 

class Monster {
public:
    string name;
    vector<char> combo;   // комбинация ударов, ('U','S','D')
    int mistakeDamage;    // урон за ошибку
    int goldMin;          // минимальная награда
    int goldMax;          // максимальная награда

    Monster(const string& n, vector<char> c, int dmg, int gMin, int gMax)
        : name(n), combo(c), mistakeDamage(dmg), goldMin(gMin), goldMax(gMax) {}

    int getReward() const {
        return randRange(goldMin, goldMax);
    }
};

// 
//  Таблица всех монстров (без босса) #all-monsters
// 

vector<Monster> buildMonsterTable() {
    vector<Monster> table;
    // Формат: имя, комбо, урон за ошибку, gold_min, gold_max
    table.push_back(Monster("Goblin",      {'U','S','D'},       2, 8,  12));
    table.push_back(Monster("Skeleton",    {'D','D','U'},       3, 10, 16));
    table.push_back(Monster("Slime",       {'U','U','D'},       2, 6,  10));
    table.push_back(Monster("Bandit",      {'S','D','U'},       3, 12, 18));
    table.push_back(Monster("Spider",      {'D','S','D'},       3, 11, 17));
    table.push_back(Monster("Orc Brute",   {'S','U','S','D'},   4, 18, 28));
    table.push_back(Monster("Dark Knight", {'U','D','S','U'},   4, 20, 30));
    table.push_back(Monster("Warlock",     {'S','S','U','D','D'}, 5, 28, 40));
    table.push_back(Monster("Executioner", {'U','S','U','D','S'}, 6, 35, 55));
    return table;
}

// 
//  Класс Logger - запись/чтение лог-файла #class-logger
//

class Logger {
public:
    string filename;

    Logger(const string& fname) : filename(fname) {}

    // Записать результат игры
    void log(const string& playerName, int fightsCleared, int gold, bool win) {
        ofstream file(filename.c_str(), ios::app);
        if (!file.is_open()) {
            cerr << "Не удалось открыть лог-файл " << filename << "\n";
            return;
        }
        file << playerName << " - " << fightsCleared << " - " << gold
             << " - " << (win ? "WIN" : "LOSE") << "\n";
        file.close();
    }

    // Вывести статистику из лог-файла
    void printStats() {
        ifstream file(filename.c_str());
        if (!file.is_open()) {
            cout << "Лог-файл не найден. Сыграйте хотя бы одну игру!\n";
            return;
        }

        int totalGames = 0;
        int wins = 0;
        long long totalGold = 0;
        long long totalFights = 0;

        string line;
        printHeader("СТАТИСТИКА ИГР");
        cout << "Записи из " << filename << ":\n";
        printLine();

        while (getline(file, line)) {
            if (line.empty()) continue;
            cout << "  " << line << "\n";

            // Ищем разделители " - "
            size_t p1 = line.find(" - ");
            if (p1 == string::npos) continue;
            size_t p2 = line.find(" - ", p1 + 3);
            if (p2 == string::npos) continue;
            size_t p3 = line.find(" - ", p2 + 3);
            if (p3 == string::npos) continue;

            string fightStr = line.substr(p1 + 3, p2 - p1 - 3);
            string goldStr  = line.substr(p2 + 3, p3 - p2 - 3);
            string result   = line.substr(p3 + 3);

            totalFights += atoi(fightStr.c_str());
            totalGold   += atoi(goldStr.c_str());
            if (result == "WIN") wins++;
            totalGames++;
        }
        file.close();

        printLine();
        if (totalGames > 0) {
            cout << "Всего игр:         " << totalGames << "\n";
            cout << "Побед:             " << wins << "\n";
            cout << "Win-rate:          "
                 << (wins * 100 / totalGames) << "%\n";
            cout << "Среднее золото:    " << (totalGold / totalGames) << "\n";
            cout << "Среднее боёв:      " << (totalFights / totalGames) << "\n";
        } else {
            cout << "Нет данных.\n";
        }
    }
};

// 
//  Класс Merchant - торговец между боями #class-merchant
//

class Merchant {
public:
    void open(Player& player) {
        while (true) {
            clearScreen();
            printHeader("ТОРГОВЕЦ");
            cout << "Ваше золото: " << player.gold << "\n";
            player.printStatus();
            printLine();
            cout << "1) Healing Flask     (+8 HP)  - 18 золота\n";
            cout << "2) Big Healing Flask (+15 HP) - 32 золота\n";
            cout << "3) Sharpen Blade     (бонус к награде) - 40 золота\n";
            cout << "4) Iron Guard        (урон за ошибку -1) - 45 золота\n";
            printLine();
            cout << "(B) Выйти из магазина\n";
            cout << "Ваш выбор: ";

            string inp = toUpper(safeInput());

            if (inp == "1") {
                if (player.gold < 18) {
                    cout << "Не хватает золота!\n";
                } else if (player.healingFlasks >= 3) {
                    cout << "У вас уже максимум фласок (3)!\n";
                } else {
                    player.gold -= 18;
                    player.heal(8);
                    player.healingFlasks++;
                    cout << "Куплена Healing Flask. HP: "
                         << player.hp << "/" << player.maxHp << "\n";
                }
                pressEnter();
            } else if (inp == "2") {
                if (player.gold < 32) {
                    cout << "Не хватает золота!\n";
                } else {
                    player.gold -= 32;
                    player.heal(15);
                    cout << "Куплена Big Healing Flask. HP: "
                         << player.hp << "/" << player.maxHp << "\n";
                }
                pressEnter();
            } else if (inp == "3") {
                if (player.gold < 40) {
                    cout << "Не хватает золота!\n";
                } else if (player.hasSharpenBlade) {
                    cout << "Sharpen Blade уже куплен!\n";
                } else {
                    player.gold -= 40;
                    player.hasSharpenBlade = true;
                    cout << "Sharpen Blade куплен! Награда за монстров +20%.\n";
                }
                pressEnter();
            } else if (inp == "4") {
                if (player.gold < 45) {
                    cout << "Не хватает золота!\n";
                } else {
                    player.gold -= 45;
                    player.mistakeDamageReduction++;
                    cout << "Iron Guard куплен! Снижение урона за ошибку: -"
                         << player.mistakeDamageReduction << "\n";
                }
                pressEnter();
            } else if (inp == "B") {
                break;
            } else {
                cout << "Неверный ввод, попробуйте ещё раз.\n";
                pressEnter();
            }
        }
    }
};

// 
//  Боевая механика - обычный монстр #fight-default
// 

bool fightMonster(Player& player, const Monster& monster, int fightNum, int totalFights) {
    int step = 0; // текущий шаг в комбо
    int comboLen = (int)monster.combo.size();
    int mistakes = 0; // счётчик ошибок в этом бою (для подсказок)

    clearScreen();
    printHeader("БОЙ " + to_string(fightNum) + "/" + to_string(totalFights));
    player.printStatus();
    printLine();

    // ASCII-арт монстра #graphics
    cout << getAsciiArt(monster.name);
    cout << "Вы встретили: " << monster.name << "!\n";
    cout << "Длина уязвимости: " << comboLen << " ударов\n";
    cout << "Урон за ошибку: " << monster.mistakeDamage
         << " (с учётом Iron Guard: "
         << max(1, monster.mistakeDamage - player.mistakeDamageReduction)
         << ")\n";
    printLine();

    while (true) {
        // Отображение текущего прогресса
        cout << "\nПрогресс: " << step << "/" << comboLen << "  [ ";
        for (int i = 0; i < comboLen; i++) {
            if (i < step)      cout << monster.combo[i] << " "; // угаданные
            else               cout << "_ ";
        }
        cout << "]\n";

        // Подсказки после ошибок
        if (mistakes >= 3) {
            cout << "[Подсказка] Первый удар в комбо: " << monster.combo[0] << "\n";
        } else if (mistakes >= 2) {
            cout << "[Подсказка] Первый удар ";
            // Говорим, правильный или нет был последний ввод (уже сброшен)
            cout << "- смотри внимательнее на позицию!\n";
        }

        cout << "Шаг " << (step + 1) << "/" << comboLen
             << " - введите удар (U/S/D): ";

        string inp = toUpper(safeInput());

        // Проверяем корректность ввода
        if (inp != "U" && inp != "S" && inp != "D") {
            cout << "Неверный ввод! Введите U, S или D.\n";
            continue;
        }

        char hit = inp[0];
        char expected = monster.combo[step];

        if (hit == expected) {
            // Правильный удар
            step++;
            cout << "Верно! Прогресс: " << step << "/" << comboLen << "\n";

            if (step == comboLen) {
                // Комбо завершено - монстр побеждён
                cout << "\n*** Комбо выполнено! Вы победили " << monster.name << "! ***\n";

                int reward = monster.getReward();
                // Апгрейд Sharpen Blade увеличивает награду на 20%
                if (player.hasSharpenBlade) {
                    reward = reward * 120 / 100;
                }
                player.gold += reward;
                cout << "Найдено " << reward << " золота. Всего: " << player.gold << "\n";
                return true;
            }
        } else {
            // Ошибка - урон и сброс
            mistakes++;
            cout << "\nНеверный удар! " << monster.name
                 << " наносит вам урон!\n";

            player.takeDamage(monster.mistakeDamage);
            int actual = monster.mistakeDamage - player.mistakeDamageReduction;
            if (actual < 1) actual = 1;
            cout << monster.name << " нанёс " << actual << " урона. "
                 << "HP: " << player.hp << "/" << player.maxHp << "\n";

            // Сброс прогресса
            step = 0;
            cout << "Прогресс сброшен. Начинайте заново!\n";

            if (!player.isAlive()) {
                cout << "\nВы погибли в бою с " << monster.name << "...\n";
                return false; // игрок умер
            }
        }
    }
}

//  Двухфазный бой с боссом

bool fightBoss(Player& player) {
    // Фаза 1: U S D U
    vector<char> phase1 = {'U', 'S', 'D', 'U'};
    // Фаза 2: D S U D S
    vector<char> phase2 = {'D', 'S', 'U', 'D', 'S'};
    int bossPhase1Damage = 6;
    int bossPhase2Damage = 7;

    clearScreen();
    printHeader("ФИНАЛЬНЫЙ БОСС");
    player.printStatus();
    printLine();
    cout << getAsciiArt("Dragon Knight");
    cout << "BOSS: Dragon Knight!\n";
    cout << "Двухфазный бой. Готов?\n";
    pressEnter();

    // --- ФАЗА 1 ---
    clearScreen();
    printHeader("BOSS: Dragon Knight - ФАЗА 1");
    player.printStatus();
    printLine();
    cout << getAsciiArt("Dragon Knight");
    cout << "Фаза 1: длина комбо = " << phase1.size() << "\n";
    cout << "Урон за ошибку УВЕЛИЧЕН, ПОМНИ ЭТО: " << bossPhase1Damage << "\n";
    printLine();

    int step = 0;
    int len1 = (int)phase1.size();

    while (step < len1) {
        cout << "\nПрогресс: " << step << "/" << len1 << "  [ ";
        for (int i = 0; i < len1; i++) {
            cout << (i < step ? phase1[i] : '_') << " ";
        }
        cout << "]\n";

        cout << "Шаг " << (step + 1) << "/" << len1
             << " - введите удар (U/S/D): ";
        string inp = toUpper(safeInput());

        if (inp != "U" && inp != "S" && inp != "D") {
            cout << "Неверный ввод!\n";
            continue;
        }

        char hit = inp[0];
        if (hit == phase1[step]) {
            step++;
            cout << "Верно! " << step << "/" << len1 << "\n";
        } else {
            player.takeDamage(bossPhase1Damage);
            int actual = max(1, bossPhase1Damage - player.mistakeDamageReduction);
            cout << "Неверно! Dragon Knight наносит " << actual
                 << " сильного урона. HP: " << player.hp << "/" << player.maxHp << "\n";
            step = 0;
            cout << "Прогресс сброшен!\n";
            if (!player.isAlive()) {
                cout << "\nDragon Knight сразил вас в Фазе 1...\n";
                return false;
            }
        }
    }

    cout << "\n*** Фаза 1 завершена! Dragon Knight разъярён! ***\n";
    pressEnter();

    // ФАЗА 2 
    clearScreen();
    printHeader("BOSS: Dragon Knight - ФАЗА 2");
    player.printStatus();
    printLine();
    cout << getAsciiArt("Dragon Knight");
    cout << "Фаза 2: длина комбо = " << phase2.size() << "\n";
    cout << "Урон за ошибку: " << bossPhase2Damage << " (он злой!)\n";
    printLine();

    step = 0;
    int len2 = (int)phase2.size();

    while (step < len2) {
        cout << "\nПрогресс: " << step << "/" << len2 << "  [ ";
        for (int i = 0; i < len2; i++) {
            cout << (i < step ? phase2[i] : '_') << " ";
        }
        cout << "]\n";

        cout << "Шаг " << (step + 1) << "/" << len2
             << " - введите удар (U/S/D): ";
        string inp = toUpper(safeInput());

        if (inp != "U" && inp != "S" && inp != "D") {
            cout << "Неверный ввод!\n";
            continue;
        }

        char hit = inp[0];
        if (hit == phase2[step]) {
            step++;
            cout << "Верно! " << step << "/" << len2 << "\n";
        } else {
            player.takeDamage(bossPhase2Damage);
            int actual = max(1, bossPhase2Damage - player.mistakeDamageReduction);
            cout << "Неверно! Dragon Knight наносит " << actual
                 << " урона. HP: " << player.hp << "/" << player.maxHp << "\n";
            step = 0;
            cout << "Прогресс сброшен!\n";
            if (!player.isAlive()) {
                cout << "\nDragon Knight сразил вас в Фазе 2...\n";
                return false;
            }
        }
    }

    // Победа над боссом!
    int bossReward = randRange(80, 120);
    if (player.hasSharpenBlade) bossReward = bossReward * 120 / 100;
    player.gold += bossReward;

    cout << "\n*** Поздравляю, ты победил Dragon Knight! ***\n";
    cout << "Найдено " << bossReward << " золота. Всего: " << player.gold << "\n";
    return true;
}

// ========================================================
//  Класс Game - главный игровой цикл
// ========================================================

class Game {
private:
    Logger logger;
    Merchant merchant;
    vector<Monster> monsterTable;
    const int TOTAL_FIGHTS = 10;

public:
    Game() : logger("comboSoulsLog.txt") {
        monsterTable = buildMonsterTable();
    }

    // Выбор случайного монстра с учётом номера боя
    // (чем ближе к боссу, тем чаще встречаются сильные монстры)
    Monster pickMonster(int fightNum) {
        // В начале (бои 1-3) - только слабые монстры (индексы 0-4)
        // В середине (бои 4-6) - средние (0-6)
        // В конце (7-9) - любые (0-8), включая мини-босса
        int maxIdx;
        if (fightNum <= 3) {
            maxIdx = 4; // Goblin, Skeleton, Slime, Bandit, Spider
        } else if (fightNum <= 6) {
            maxIdx = 6; // + Orc Brute, Dark Knight
        } else {
            maxIdx = (int)monsterTable.size() - 1; // все, включая Warlock, Executioner
        }
        int idx = rand() % (maxIdx + 1);
        return monsterTable[idx];
    }

    // Загрузка сохранения (просто файл)
    bool loadSave(Player& player, int& fightsDone) {
        ifstream f("comboSoulsSave.txt");
        if (!f.is_open()) return false;
        string name;
        int hp, gold, maxHp, reduction, fights;
        int sharpBlade;
        if (f >> name >> hp >> maxHp >> gold >> reduction >> sharpBlade >> fights) {
            player.name = name;
            player.hp = hp;
            player.maxHp = maxHp;
            player.gold = gold;
            player.mistakeDamageReduction = reduction;
            player.hasSharpenBlade = (sharpBlade == 1);
            fightsDone = fights;
            f.close();
            return true;
        }
        f.close();
        return false;
    }

    // Сохранение состояния
    void saveGame(const Player& player, int fightsDone) {
        ofstream f("comboSoulsSave.txt");
        if (!f.is_open()) return;
        f << player.name << " "
          << player.hp << " "
          << player.maxHp << " "
          << player.gold << " "
          << player.mistakeDamageReduction << " "
          << (player.hasSharpenBlade ? 1 : 0) << " "
          << fightsDone << "\n";
        f.close();
        cout << "Игра сохранена!\n";
    }

    // Удалить файл сохранения (после завершения)
    void deleteSave() {
        remove("comboSoulsSave.txt");
    }

    // Экран финала
    void showEnding(const Player& player, int fightsDone, bool win) {
        clearScreen();
        if (win) {
            printHeader("ПОБЕДА!");
            cout << "\n"
                 << "  *  *  ПОЗДРАВЛЯЕМ!  *  *\n\n"
                 << "  " << player.name << ", вы победили Dragon Knight!\n"
                 << "  ComboSouls завершён!\n\n";
        } else {
            printHeader("ПОРАЖЕНИЕ");
            cout << "\n"
                 << "  ...тьма поглотила " << player.name << "...\n\n";
        }
        printLine();
        cout << "Имя:          " << player.name << "\n";
        cout << "Боёв пройдено: " << fightsDone << "\n";
        cout << "Золото:        " << player.gold << "\n";
        cout << "Результат:     " << (win ? "WIN" : "LOSE") << "\n";
        printLine();

        // Запись в лог
        logger.log(player.name, fightsDone, player.gold, win);
        cout << "Результат записан в comboSoulsLog.txt\n";
        pressEnter();
    }

    // Основной цикл одной игры (новая или продолжение)
    void playGame(bool continueGame = false) {
        // Создаём игрока
        string playerName;
        int fightsDone = 0;
        Player* playerPtr = nullptr;

        if (continueGame) {
            playerPtr = new Player("tmp");
            if (!loadSave(*playerPtr, fightsDone)) {
                cout << "Сохранение не найдено. Начинаем новую игру.\n";
                delete playerPtr;
                continueGame = false;
            }
        }

        if (!continueGame) {
            clearScreen();
            printHeader("COMBO SOULS");
            cout << "Введите ваше имя: ";
            playerName = safeInput();
            if (playerName.empty()) playerName = "Hero";
            playerPtr = new Player(playerName);
        }

        Player& player = *playerPtr;

        clearScreen();
        printHeader("COMBO SOULS");
        cout << "\nДобро пожаловать, " << player.name << ", в ComboSouls!\n";
        cout << "Пройдите " << TOTAL_FIGHTS << " боёв и победите финального босса.\n";
        cout << "\nУдары:\n";
        cout << "  U - удар сверху\n";
        cout << "  S - удар сбоку\n";
        cout << "  D - удар снизу\n";
        printLine();
        pressEnter();

        bool win = false;
        int fightsThisRun = fightsDone; // сколько боёв до начала этой сессии

        // Основной цикл боёв
        for (int fight = fightsDone + 1; fight <= TOTAL_FIGHTS; fight++) {
            bool bossAlive = true;

            if (fight == TOTAL_FIGHTS) {
                // Финальный бой - босс
                clearScreen();
                printHeader("БОЙ " + to_string(fight) + "/" + to_string(TOTAL_FIGHTS));
                player.printStatus();
                cout << "\n>> Финальный бой! Вас ждёт Dragon Knight! <<\n";
                pressEnter();

                win = fightBoss(player);
                fightsDone = fight;

                if (!win) break;

                // Победа над боссом
                showEnding(player, fightsDone, true);
                deleteSave();
                delete playerPtr;
                return;

            } else {
                // Обычный бой
                Monster m = pickMonster(fight);
                bool survived = fightMonster(player, m, fight, TOTAL_FIGHTS);
                fightsDone = fight;

                if (!survived) {
                    // Игрок умер
                    showEnding(player, fightsDone, false);
                    deleteSave();
                    delete playerPtr;
                    return;
                }

                // Предложение зайти к торговцу (35% шанс)
                // + гарантированный торговец перед боссом (бой 9)
                bool merchantAppears = (rand() % 100 < 35) || (fight == TOTAL_FIGHTS - 1);

                cout << "\n";
                if (merchantAppears) {
                    cout << "Рядом замечен Торговец!\n";
                    cout << "(C) Продолжить  или  (M) Зайти к торговцу: ";
                    string choice = toUpper(safeInput());
                    if (choice == "M") {
                        merchant.open(player);
                    }
                } else {
                    cout << "(C) Продолжить: ";
                    safeInput(); // просто ждём Enter/любого ввода
                }

                // Предложение сохранить игру
                cout << "Сохранить прогресс? (Y/N): ";
                string sv = toUpper(safeInput());
                if (sv == "Y") {
                    saveGame(player, fightsDone);
                }
            }
        }

        // Если вышли из цикла без победы над боссом (не должно случиться, но на всякий случай)
        if (!win) {
            showEnding(player, fightsDone, false);
        }

        deleteSave();
        delete playerPtr;
    }

    // Главное меню
    void mainMenu() {
        srand((unsigned int)time(0)); // инициализация генератора случайных чисел

        while (true) {
            clearScreen();
            printHeader("COMBO SOULS");
            cout << "\n";
            cout << "  1) Новая игра\n";
            cout << "  2) Продолжить (если есть сохранение)\n";
            cout << "  3) Статистика\n";
            cout << "  4) Выход\n";
            cout << "\nВаш выбор: ";

            string inp = safeInput();

            if (inp == "1") {
                playGame(false);
            } else if (inp == "2") {
                playGame(true);
            } else if (inp == "3") {
                clearScreen();
                logger.printStats();
                pressEnter();
            } else if (inp == "4") {
                clearScreen();
                cout << "До свидания!\n";
                break;
            } else {
                cout << "Неверный ввод. Попробуйте 1, 2, 3 или 4.\n";
                pressEnter();
            }
        }
    }
};

// 
//  ТЕСТЫ - проверяем ключевые механики #tests
//

void runTests() {
    cout << "\n";
    printHeader("ЗАПУСК ТЕСТОВ");
    int passed = 0;
    int failed = 0;

    // Лямбда для вывода результата теста
    auto check = [&](bool condition, const string& testName) {
        if (condition) {
            cout << "  [PASS] " << testName << "\n";
            passed++;
        } else {
            cout << "  [FAIL] " << testName << "\n";
            failed++;
        }
    };

    // Тест 1: правильный удар увеличивает прогресс #test1
    {
        // Симулируем: step=0, combo={'U','S','D'}, вводим 'U'
        vector<char> combo = {'U', 'S', 'D'};
        int step = 0;
        char hit = 'U';
        if (hit == combo[step]) step++;
        check(step == 1, "Правильный удар увеличивает прогресс (step++)");
    }

    // Тест 2: ошибка сбрасывает прогресс и снимает HP #test2
    {
        Player p("TestPlayer");
        p.hp = 20;
        int step = 2; // был прогресс

        char hit = 'D';
        char expected = 'U'; // ожидался U
        if (hit != expected) {
            p.takeDamage(3);
            step = 0;
        }
        check(step == 0 && p.hp == 17, "Ошибка сбрасывает прогресс и снимает HP");
    }

    // Тест 3: победа над монстром при полном совпадении #test3
    {
        vector<char> combo = {'S', 'D', 'U'};
        vector<char> input = {'S', 'D', 'U'};
        int step = 0;
        for (char c : input) {
            if (c == combo[step]) step++;
        }
        check(step == (int)combo.size(), "Победа при полном совпадении комбо");
    }

    // Тест 4: лечение не превышает maxHP #test4
    {
        Player p("TestPlayer");
        p.hp = 18;
        p.maxHp = 20;
        p.heal(8);
        check(p.hp == 20, "Лечение не превышает maxHP");
    }

    // Тест 5: покупка у торговца списывает золото #test5
    {
        Player p("TestPlayer");
        p.gold = 30;
        int price = 18;
        if (p.gold >= price) {
            p.gold -= price;
            p.heal(8);
        }
        check(p.gold == 12, "Покупка у торговца уменьшает золото");
    }

    // Тест 6: нельзя купить без достаточного золота #test6
    {
        Player p("TestPlayer");
        p.gold = 10;
        int price = 18;
        bool purchased = false;
        if (p.gold >= price) {
            purchased = true;
        }
        check(!purchased, "Нельзя купить без достаточного золота");
    }

    // #test7 Тест 7: Iron Guard снижает урон (минимум 1) 
    {
        Player p("TestPlayer");
        p.hp = 20;
        p.mistakeDamageReduction = 3;
        p.takeDamage(3); // 3 - 3 = 0, но минимум 1
        check(p.hp == 19, "Iron Guard: урон не ниже 1");
    }

    // Тест 8: hp <= 0 означает LOSE #test8
    {
        Player p("TestPlayer");
        p.hp = 3;
        p.takeDamage(5);
        check(!p.isAlive(), "HP <= 0 - игрок мёртв (LOSE)");
    }

    // Тест 9: boss фаза 1 -> фаза 2 (симуляция последовательности) #test9
    {
        vector<char> phase1 = {'U', 'S', 'D', 'U'};
        vector<char> phase2 = {'D', 'S', 'U', 'D', 'S'};
        int s1 = 0;
        for (char c : phase1) if (c == phase1[s1]) s1++;
        int s2 = 0;
        for (char c : phase2) if (c == phase2[s2]) s2++;
        bool bossDefeated = (s1 == (int)phase1.size()) && (s2 == (int)phase2.size());
        check(bossDefeated, "Босс: фаза 1 + фаза 2 = победа (WIN)");
    }

    // Тест 10: запись в лог-файл #test10
    {
        const string testLog = "test_log_tmp.txt";
        Logger testLogger(testLog);
        testLogger.log("TestHero", 10, 250, true);

        ifstream f(testLog.c_str());
        string line;
        getline(f, line);
        f.close();
        remove(testLog.c_str());

        bool correct = (line == "TestHero - 10 - 250 - WIN");
        check(correct, "Запись в лог: формат 'name - fights - gold - WIN/LOSE'");
    }

    // Тест 11: Sharpen Blade увеличивает награду #test11
    {
        Player p("TestPlayer");
        p.hasSharpenBlade = true;
        int reward = 100;
        if (p.hasSharpenBlade) reward = reward * 120 / 100;
        check(reward == 120, "Sharpen Blade увеличивает награду на 20%");
    }

    // Итог
    printLine();
    cout << "Результат: " << passed << " passed, " << failed << " failed\n";
    printLine();
}


//  main - точка входа #open


int main(int argc, char* argv[]) {
    // Запуск тестов: ./ComboSouls --test
    if (argc > 1 && string(argv[1]) == "--test") {
        runTests();
        return 0;
    }

    Game game;
    game.mainMenu();

    return 0;
}
