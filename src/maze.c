#include "maze.h"

void clear_screen() { printf("\033[H\033[J"); }

void start() {
  printf("=========================================\n");
  printf("       M A Z E R   G E N E R A T O R     \n");
  printf("=========================================\n");
  printf(" Пожалуйста, выберите режим:\n");
  printf(" [1] Загрузить лабиринт из файла\n");
  printf(" [2] Сгенерировать новый лабиринт\n");
  printf(" [3] Загрузить пещеру из файла\n");
  printf(" [q] Выход\n");
  printf("=========================================\n");
  char ch;
  scanf("%c", &ch);
  clear_screen();
  mode(ch);
}

int mode(char ch) {
  static Maze current_maze; // Сохраняем лабиринт между вызовами
  switch (ch) {
  case '1':
    printf("Введите имя файла: ");
    char filename[100];
    scanf("%99s", filename);
    if (!reading_maze(&current_maze, filename)) {
      drawing_maze(&current_maze);
      char answer;
      printf("Хотите решить этот лабиринт? (y/n): ");
      scanf(" %c", &answer);
      while (getchar() != '\n')
        ;

      while (answer == 'y' || answer == 'Y') {
        find_and_draw_path(&current_maze);

        printf("Хотите решить лабиринт с другими точками? (y/n): ");
        scanf(" %c", &answer);
        while (getchar() != '\n')
          ;
      }
      printf("Поиск пути завершен.\n");
    } else {
      printf("Ошибка при инициализации лабиринта\n");
    }
    break;
  case '2':
    printf("Введите размеры лабиринта: ");
    if (scanf("%d %d", &current_maze.rows, &current_maze.cols) == 2) {
      if (check_size(current_maze.rows, current_maze.cols)) {
        printf("Недопустимые размеры лабиринта\n");
      } else {
        generate_maze(&current_maze);
        drawing_maze(&current_maze);
        printf("\nВведите имя файла для сохранения: ");
        char save_filename[100];
        scanf("%99s", save_filename);
        save_maze(&current_maze, save_filename);
        char answer;
        printf("Хотите решить этот лабиринт? (y/n): ");
        scanf(" %c", &answer);
        while (getchar() != '\n')
          ;

        while (answer == 'y' || answer == 'Y') {
          find_and_draw_path(&current_maze);

          printf("Хотите решить лабиринт с другими точками? (y/n): ");
          scanf(" %c", &answer);
          while (getchar() != '\n')
            ;
        }
        printf("Поиск пути завершен.\n");
      }
    } else {
      printf("Ошибка чтения размеров лабиринта\n");
      while (getchar() != '\n')
        ;
    }
    break;
  case '3':
    cave_generation_menu();
    break;
  case 'q' || 'Q':
    return 1;
  }
  return 0;
}

int reading_maze(Maze *maze, char *filename) {
  int flag = 0;
  FILE *file = fopen(filename, "r");
  if (!file) {
    printf("Ошибка открытия файла\n");
    flag = 1;
  } else {
    if (fscanf(file, "%d %d", &maze->rows, &maze->cols) != 2) {
      printf("Ошибка чтения размеров лабиринта\n");
      flag = 1;
    } else {
      if (check_size(maze->rows, maze->cols)) {
        printf("Некорректные размеры лабиринта\n");
        flag = 1;
      }
      if (!flag &&
          (filling_maze(file, maze->horizont, maze->rows, maze->cols) ||
           filling_maze(file, maze->vertical, maze->rows, maze->cols))) {
        flag = 1;
      }
    }
    fclose(file);
  }
  return flag;
}

void drawing_maze(Maze *maze) {
  printf("+");
  for (int j = 0; j < maze->cols; j++) {
    printf("---+");
  }
  printf("\n");
  for (int i = 0; i < maze->rows; i++) {
    for (int j = 0; j < maze->cols; j++) {
      if (j == 0) {
        printf("|");
      }
      if (j == maze->cols - 1) {
        printf("   |");
      }
      if (maze->horizont[i][j] == 1 && j != maze->cols - 1) {
        printf("   |");
      } else {
        printf("    ");
      }
    }
    printf("\n+");
    for (int j = 0; j < maze->cols; j++) {
      if (maze->vertical[i][j] == 1 || i == maze->rows - 1) {
        printf("---+");
      } else {
        printf("   +");
      }
    }
    printf("\n");
  }
}

int filling_maze(FILE *file, int mass[MAX_SIZE][MAX_SIZE], int rows, int cols) {
  int flag = 0;
  for (int i = 0; i < rows && !flag; i++) {
    for (int j = 0; j < cols && !flag; j++) {
      if (fscanf(file, "%d", &mass[i][j]) != 1 ||
          (mass[i][j] != 0 && mass[i][j] != 1)) {
        printf("Ошибка чтения стен лабиринта\n");
        flag = 1;
      }
    }
  }
  return flag;
}

void fill_maze_with_zeros(Maze *maze) {
  for (int i = 0; i < maze->rows; i++) {
    for (int j = 0; j < maze->cols; j++) {
      maze->horizont[i][j] = 0;
      maze->vertical[i][j] = 0;
    }
  }
}

void case_2_process(Maze *maze_2) {
  if (scanf("%d %d", &maze_2->rows, &maze_2->cols) != 2) {
    printf("Ошибка чтения размеров лабиринта\n");
  } else {
    if (check_size(maze_2->rows, maze_2->cols)) {
      printf("Недопустимые размеры лабиринта\n");
    } else {
      generate_maze(maze_2);
      drawing_maze(maze_2);
      printf("\nВведите имя файла для сохранения: ");
      char filename_2[100];
      scanf("%s", filename_2);
      save_maze(maze_2, filename_2);
    }
  }
}

void generate_maze(Maze *maze) {
  srand(time(NULL));
  fill_maze_with_zeros(maze);
  generate_maze_borders(maze);
  int set[MAX_SIZE] = {0};
  int set_number = 1;
  for (int i = 0; i < maze->rows - 1; i++) {
    generate_maze_horizontal_walls(maze, i, set, &set_number);
    generate_maze_vertical_walls(maze, i, set);
    for (int j = 0; j < maze->cols; j++) {
      if (maze->vertical[i][j] == 1) {
        set[j] = 0;
      }
    }
  }
  generate_maze_last_row(maze, set, set_number);
}

void generate_maze_borders(Maze *maze) {
  for (int i = 0; i < maze->rows; i++) {
    maze->horizont[i][maze->cols - 1] = 1;
  }
  for (int j = 0; j < maze->cols; j++) {
    maze->vertical[maze->rows - 1][j] = 1;
  }
}

void generate_maze_horizontal_walls(Maze *maze, int i, int set[],
                                    int *set_number) {
  for (int j = 0; j < maze->cols; j++) {
    if (set[j] == 0) {
      set[j] = *set_number;
      (*set_number)++;
    }
  }
  for (int j = 0; j < maze->cols - 1; j++) {
    if (set[j] != set[j + 1]) {
      if (rand() % 2 == 0) {
        maze->horizont[i][j] = 0;
        int old = set[j + 1];
        for (int k = 0; k < maze->cols; k++) {
          if (set[k] == old)
            set[k] = set[j];
        }
      } else {
        maze->horizont[i][j] = 1;
      }
    } else {
      maze->horizont[i][j] = 1;
    }
  }
  maze->horizont[i][maze->cols - 1] = 1;
}

void generate_maze_vertical_walls(Maze *maze, int i, int set[]) {
  int is_bottom_wall[MAX_SIZE * MAX_SIZE] = {0};
  int count[MAX_SIZE * MAX_SIZE] = {0};
  for (int j = 0; j < maze->cols; j++) {
    count[set[j]]++;
  }
  for (int j = 0; j < maze->cols; j++) {
    if ((rand() % 2 == 0) || count[set[j]] == 1) {
      maze->vertical[i][j] = 0;
      is_bottom_wall[set[j]] = 1;
    } else {
      maze->vertical[i][j] = 1;
    }
  }
  for (int j = 0; j < maze->cols; j++) {
    if (!is_bottom_wall[set[j]]) {
      maze->vertical[i][j] = 0;
      is_bottom_wall[set[j]] = 1;
    }
  }
}

void generate_maze_last_row(Maze *maze, int set[], int set_number) {
  int last_row = maze->rows - 1;
  for (int j = 0; j < maze->cols; j++) {
    if (set[j] == 0) {
      set[j] = set_number++;
    }
  }
  for (int j = 0; j < maze->cols - 1; j++) {
    if (set[j] != set[j + 1]) {
      maze->horizont[last_row][j] = 0;
      int old = set[j + 1];
      for (int k = 0; k < maze->cols; k++) {
        if (set[k] == old)
          set[k] = set[j];
      }
    } else {
      maze->horizont[last_row][j] = 1;
    }
  }
  maze->horizont[last_row][maze->cols - 1] = 1;
  for (int j = 0; j < maze->cols; j++) {
    maze->vertical[last_row][j] = 1;
  }
}

int check_size(int rows, int cols) {
  return (rows > MAX_SIZE || cols > MAX_SIZE || rows <= 0 || cols <= 0);
}

void save_maze(Maze *maze, char *filename) {
  FILE *file = fopen(filename, "w");
  if (!file) {
    printf("Не удалось открыть файл\n");
    return;
  } else {
    fprintf(file, "%d %d\n", maze->rows, maze->cols);
    for (int i = 0; i < maze->rows; i++) {
      for (int j = 0; j < maze->cols; j++) {
        fprintf(file, "%d ", maze->horizont[i][j]);
      }
      fprintf(file, "\n");
    }
    fprintf(file, "\n");
    for (int i = 0; i < maze->rows; i++) {
      for (int j = 0; j < maze->cols; j++) {
        fprintf(file, "%d ", maze->vertical[i][j]);
      }
      fprintf(file, "\n");
    }
    fclose(file);
    printf("Лабиринт успешно сохранён в %s\n", filename);
  }
}

void find_and_draw_path(Maze *maze) {
  if (maze->rows == 0 || maze->cols == 0) {
    printf("Лабиринт не инициализирован!\n");
    return;
  }
  Point start, end;
  printf("Введите начальную точку (строка столбец, индексы с 0): ");
  while (scanf("%d %d", &start.row, &start.col) != 2) {
    printf("Некорректный ввод. Пожалуйста, введите два числа: ");
    while (getchar() != '\n')
      ;
  }
  printf("Введите конечную точку (строка столбец, индексы с 0): ");
  while (scanf("%d %d", &end.row, &end.col) != 2) {
    printf("Некорректный ввод. Пожалуйста, введите два числа: ");
    while (getchar() != '\n')
      ;
  }
  if (start.row < 0 || start.row >= maze->rows || start.col < 0 ||
      start.col >= maze->cols) {
    printf("Ошибка: начальная точка находится за пределами лабиринта\n");
    printf("Лабиринт имеет размер %dx%d (индексы от 0 до %d и 0 до %d)\n",
           maze->rows, maze->cols, maze->rows - 1, maze->cols - 1);
    return;
  }
  if (end.row < 0 || end.row >= maze->rows || end.col < 0 ||
      end.col >= maze->cols) {
    printf("Ошибка: конечная точка находится за пределами лабиринта\n");
    printf("Лабиринт имеет размер %dx%d (индексы от 0 до %d и 0 до %d)\n",
           maze->rows, maze->cols, maze->rows - 1, maze->cols - 1);
    return;
  }
  Point path[MAX_SIZE * MAX_SIZE];
  int path_length = 0;
  if (find_path(maze, start, end, path, &path_length)) {
    printf("\nНайден путь длиной %d:\n", path_length);
    draw_maze_with_path(maze, path, path_length);
  } else {
    printf("\nПуть между (%d,%d) и (%d,%d) не найден!\n", start.row, start.col,
           end.row, end.col);
  }
}

int find_path(Maze *maze, Point start, Point end, Point *path,
              int *path_length) {
  int visited[MAX_SIZE][MAX_SIZE] = {0};
  Point parent[MAX_SIZE][MAX_SIZE];
  Point queue[MAX_SIZE * MAX_SIZE];
  int front = 0, rear = 0;
  queue[rear++] = start;
  visited[start.row][start.col] = 1;
  parent[start.row][start.col] = (Point){-1, -1};
  int dr[] = {-1, 0, 1, 0};
  int dc[] = {0, 1, 0, -1};
  while (front < rear) {
    Point current = queue[front++];
    if (current.row == end.row && current.col == end.col) {
      *path_length = 0;
      Point p = end;
      while (p.row != -1 && p.col != -1) {
        path[(*path_length)++] = p;
        p = parent[p.row][p.col];
      }
      for (int i = 0; i < *path_length / 2; i++) {
        Point temp = path[i];
        path[i] = path[*path_length - 1 - i];
        path[*path_length - 1 - i] = temp;
      }
      return 1;
    }
    for (int i = 0; i < 4; i++) {
      int new_row = current.row + dr[i];
      int new_col = current.col + dc[i];
      if (new_row >= 0 && new_row < maze->rows && new_col >= 0 &&
          new_col < maze->cols && !visited[new_row][new_col]) {
        int wall_between = 0;
        if (dr[i] == -1) {
          wall_between = maze->vertical[new_row][new_col];
        } else if (dr[i] == 1) {
          wall_between = maze->vertical[current.row][current.col];
        } else if (dc[i] == -1) {
          wall_between = maze->horizont[new_row][new_col];
        } else if (dc[i] == 1) {
          wall_between = maze->horizont[current.row][current.col];
        }
        if (!wall_between) {
          visited[new_row][new_col] = 1;
          parent[new_row][new_col] = current;
          queue[rear++] = (Point){new_row, new_col};
        }
      }
    }
  }
  return 0;
}

void draw_maze_with_path(Maze *maze, Point *path, int path_length) {
  int path_matrix[MAX_SIZE][MAX_SIZE] = {0};
  for (int i = 0; i < path_length; i++) {
    path_matrix[path[i].row][path[i].col] = 1;
  }
  printf("+");
  for (int j = 0; j < maze->cols; j++) {
    printf("---+");
  }
  printf("\n");
  for (int i = 0; i < maze->rows; i++) {
    for (int j = 0; j < maze->cols; j++) {
      if (j == 0)
        printf("|");
      if (path_matrix[i][j]) {
        printf(ANSI_COLOR_PATH " * " ANSI_COLOR_RESET);
      } else {
        printf("   ");
      }
      if (j == maze->cols - 1 || maze->horizont[i][j] == 1) {
        printf("|");
      } else {
        printf(" ");
      }
    }
    printf("\n+");
    for (int j = 0; j < maze->cols; j++) {
      if (maze->vertical[i][j] == 1 || i == maze->rows - 1) {
        printf("---+");
      } else {
        printf("   +");
      }
    }
    printf("\n");
  }
}

int read_cave(Cave *cave, const char *filename) {
  FILE *file = fopen(filename, "r");
  if (!file) {
    printf("Ошибка открытия файла\n");
    return 1;
  }
  if (fscanf(file, "%d %d", &cave->rows, &cave->cols) != 2) {
    printf("Ошибка чтения размеров пещеры\n");
    fclose(file);
    return 1;
  }
  if (cave->rows > MAX_SIZE || cave->cols > MAX_SIZE) {
    printf("Превышен максимальный размер пещеры\n");
    fclose(file);
    return 1;
  }
  for (int i = 0; i < cave->rows; i++) {
    for (int j = 0; j < cave->cols; j++) {
      if (fscanf(file, "%d", &cave->cells[i][j]) != 1) {
        printf("Ошибка чтения данных пещеры\n");
        fclose(file);
        return 1;
      }
    }
  }
  fclose(file);
  return 0;
}

void draw_cave(const Cave *cave) {
  clear_screen();
  int cell_width = 3;
  int cell_height = 1;
  for (int i = 0; i < cave->rows; i++) {
    for (int j = 0; j < cave->cols; j++) {
      printf("+");
      for (int w = 0; w < cell_width; w++) {
        printf("-");
      }
    }
    printf("+\n");
    for (int h = 0; h < cell_height; h++) {
      for (int j = 0; j < cave->cols; j++) {
        printf("|");
        for (int w = 0; w < cell_width; w++) {
          if (cave->cells[i][j]) {
            printf("#");
          } else {
            printf(" ");
          }
        }
      }
      printf("|\n");
    }
  }
  for (int j = 0; j < cave->cols; j++) {
    printf("+");
    for (int w = 0; w < cell_width; w++) {
      printf("-");
    }
  }
  printf("+\n");
}

void init_cave_random(Cave *cave, float init_chance) {
  for (int i = 0; i < cave->rows; i++) {
    for (int j = 0; j < cave->cols; j++) {
      cave->cells[i][j] = (rand() / (float)RAND_MAX) < init_chance ? 1 : 0;
    }
  }
}

int count_alive_neighbors(const Cave *cave, int row, int col) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0)
        continue;
      int ni = row + i;
      int nj = col + j;
      if (ni < 0 || nj < 0 || ni >= cave->rows || nj >= cave->cols) {
        count++;
      } else if (cave->cells[ni][nj] == 1) {
        count++;
      }
    }
  }
  return count;
}

void simulate_cave_step(Cave *cave, int birth_limit, int death_limit) {
  Cave new_cave = *cave;
  for (int i = 0; i < cave->rows; i++) {
    for (int j = 0; j < cave->cols; j++) {
      int neighbors = count_alive_neighbors(cave, i, j);
      if (cave->cells[i][j] == 1) {
        new_cave.cells[i][j] = (neighbors < death_limit) ? 0 : 1;
      } else {
        new_cave.cells[i][j] = (neighbors > birth_limit) ? 1 : 0;
      }
    }
  }
  *cave = new_cave;
}

void cave_generation_menu() {
  Cave cave = {0};
  int birth_limit = 4;
  int death_limit = 3;
  float init_chance = 0.45;
  int auto_delay = 300;
  clear_screen();
  printf("1. Загрузить из файла\n");
  printf("2. Сгенерировать случайную\n");
  printf("Выберите: ");
  char choice;
  scanf(" %c", &choice);
  if (choice == '1') {
    printf("Введите имя файла: ");
    char filename[100];
    scanf("%99s", filename);
    if (read_cave(&cave, filename) != 0) {
      printf("Ошибка загрузки!\n");
      sleep(1);
      return;
    }
  } else if (choice == '2') {
    printf("Введите размеры (строки столбцы): ");
    scanf("%d %d", &cave.rows, &cave.cols);
    init_cave_random(&cave, init_chance);
  } else {
    return;
  }
  while (1) {
    clear_screen();
    draw_cave(&cave);
    printf(
        "1. Установить параметры (текущие: рождение>%d, смерть<%d, шанс%.2f)\n",
        birth_limit, death_limit, init_chance);
    printf("2. Сделать шаг\n");
    printf("3. Автосимуляция\n");
    printf("0. Выход\n");
    printf("Выберите: ");
    scanf(" %c", &choice);
    switch (choice) {
    case '1':
      printf("Новые параметры (рождение смерть шанс): ");
      scanf("%d %d %f", &birth_limit, &death_limit, &init_chance);
      break;
    case '2':
      simulate_cave_step(&cave, birth_limit, death_limit);
      break;
    case '3': {
      printf("Задержка (мс): ");
      scanf("%d", &auto_delay);
      while (getchar() != '\n')
        ;
      while (1) {
        simulate_cave_step(&cave, birth_limit, death_limit);
        clear_screen();
        draw_cave(&cave);
        printf("Авторежим");
        sleep(auto_delay / 1000);
      }
      break;
    }
    case '0':
      return;
    default:
      printf("Неверный ввод!\n");
      sleep(1);
    }
  }
}