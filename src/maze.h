#ifndef MAZE_H
#define MAZE_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_SIZE 50 // Максимальный размер лабиринта или пещеры

#define ANSI_COLOR_PATH "\033[0;32m" // Зеленый цвет для пути
#define ANSI_COLOR_RESET "\033[0m"   // Сброс цвета

// Структура для пещеры
typedef struct Cave {
  int rows;
  int cols;
  int cells[MAX_SIZE][MAX_SIZE];
} Cave;

// Структура для точки
typedef struct Point {
  int row;
  int col;
} Point;

// Структура для хранения лабиринта (количество строк, количество столбцов,
// массивы с стенами справа и стенами снизу)
typedef struct Maze {
  int rows;
  int cols;
  int horizont[MAX_SIZE][MAX_SIZE];
  int vertical[MAX_SIZE][MAX_SIZE];
} Maze;

// Очищение окна терминала
void clear_screen();

// Инициалиазация (стартовое окно), получение от пользователя режима
void start();

// Обработка нажатия клавиши
int mode(char ch);

// Чтение лабиринта из файла
int reading_maze(Maze *maze, char *filename);

// Отрисовка лабиринта в терминале
void drawing_maze(Maze *maze);

// Заполнение массивов лабиринта исходя из файла
int filling_maze(FILE *file, int mass[MAX_SIZE][MAX_SIZE], int rows, int cols);

// Инициализация массивов лабиринта нулями
void fill_maze_with_zeros(Maze *maze);

// Вынес обработку режима генерации лабиринта в отдельную функцию, т.к. в свитч
// кейсе функции mode это выглядело громоздко
void case_2_process(Maze *maze_2);

// Генерация лабиринта методом Эллера
void generate_maze(Maze *maze);

// Генерация крайних границ лабиринта (правая и нижняя)
void generate_maze_borders(Maze *maze);

// Генерация стен лабиринта справа
void generate_maze_horizontal_walls(Maze *maze, int i, int set[],
                                    int *set_number);

// Генерация стен лабиринта снизу
void generate_maze_vertical_walls(Maze *maze, int i, int set[]);

// Генерация последней строки лабиринта
void generate_maze_last_row(Maze *maze, int set[], int set_number);

// Проверка размера лабиринта
int check_size(int rows, int cols);

// Сохранение лабиринта в файл
void save_maze(Maze *maze, char *filename);

// Функции для решения лабиринта
void find_and_draw_path(Maze *maze);
int find_path(Maze *maze, Point start, Point end, Point *path,
              int *path_length);
void draw_maze_with_path(Maze *maze, Point *path, int path_length);

// Функции для работы с пещерами
int read_cave(Cave *cave, const char *filename);
void draw_cave(const Cave *cave);
void init_cave_random(Cave *cave, float init_chance);
void simulate_cave_step(Cave *cave, int birth_limit, int death_limit);
void cave_generation_menu();

#endif // MAZE_H