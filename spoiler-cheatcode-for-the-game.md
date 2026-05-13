Данный файл является читкодом для игры Combo Souls, если вы не можете пройти игру. Ниже будут комбинации прохождения игры. Цифры

Монстр: Goblin ; Комбинация {'U','S','D'} ; 2, 8, 12
Монстр: Skeleton ; Комбинация {'D','D','U'},  3, 10, 16
Монстр: Slime ; Комбинация {'U','U','D'},  2, 6, 10
Монстр: Bandit ; Комбинация {'S','D','U'},  3, 12, 18
Монстр: Spider ; Комбинация {'D','S','D'},   3, 11, 17
Монстр: Orc Brute ; Комбинация {'S','U','S','D'},   4, 18, 28
Монстр: Dark Knight ; Комбинация {'U','D','S','U'},   4, 20, 30
Монстр: Warlock ; Комбинация {'S','S','U','D','D'},   5, 28, 40
Монстр: Executioner ; Комбинация {'U','S','U','D','S'}   6, 35, 55

Числа после комбинаций:
1 число - урон за ошибку
2 число - сколько минимум золота получите за победу над монстром.
3 число - сколько максимум золота получите за победу над монстром.

В формате C++ :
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