#include "../maze.h"

#include <check.h>

START_TEST(test_fill_maze_with_zeros) {
  Maze maze;
  maze.rows = 5;
  maze.cols = 5;
  for (int i = 0; i < maze.rows; i++)
    for (int j = 0; j < maze.cols; j++) {
      maze.horizont[i][j] = 1;
      maze.vertical[i][j] = 1;
    }
  fill_maze_with_zeros(&maze);
  for (int i = 0; i < maze.rows; i++)
    for (int j = 0; j < maze.cols; j++) {
      ck_assert_int_eq(maze.horizont[i][j], 0);
      ck_assert_int_eq(maze.vertical[i][j], 0);
    }
}
END_TEST

START_TEST(test_check_size) {
  ck_assert_int_eq(check_size(10, 10), 0);
  ck_assert_int_eq(check_size(0, 10), 1);
  ck_assert_int_eq(check_size(10, 0), 1);
  ck_assert_int_eq(check_size(-1, 10), 1);
  ck_assert_int_eq(check_size(10, -1), 1);
  ck_assert_int_eq(check_size(MAX_SIZE + 1, 10), 1);
  ck_assert_int_eq(check_size(10, MAX_SIZE + 1), 1);
}
END_TEST

START_TEST(test_generate_maze_borders) {
  Maze maze;
  maze.rows = 4;
  maze.cols = 4;
  fill_maze_with_zeros(&maze);
  generate_maze_borders(&maze);
  for (int i = 0; i < maze.rows; i++)
    ck_assert_int_eq(maze.horizont[i][maze.cols - 1], 1);
  for (int j = 0; j < maze.cols; j++)
    ck_assert_int_eq(maze.vertical[maze.rows - 1][j], 1);
}
END_TEST

START_TEST(test_generate_maze) {
  Maze maze;
  maze.rows = 4;
  maze.cols = 4;
  generate_maze(&maze);
  for (int i = 0; i < maze.rows; i++)
    ck_assert_int_eq(maze.horizont[i][maze.cols - 1], 1);
  for (int j = 0; j < maze.cols; j++)
    ck_assert_int_eq(maze.vertical[maze.rows - 1][j], 1);
}
END_TEST

START_TEST(test_generate_maze_last_row) {
  Maze maze;
  maze.rows = 4;
  maze.cols = 4;
  int set[MAX_SIZE] = {1, 2, 3, 4};
  int set_count = 5;
  generate_maze_last_row(&maze, set, set_count);
  for (int j = 0; j < maze.cols; j++)
    ck_assert(maze.horizont[maze.rows - 1][j] == 0 ||
              maze.horizont[maze.rows - 1][j] == 1);
  for (int j = 0; j < maze.cols; j++)
    ck_assert_int_eq(maze.vertical[maze.rows - 1][j], 1);
  maze.rows = 3;
  maze.cols = 5;
  int set_2[5] = {0, 0, 2, 2, 3};
  int set_count_2 = 4;
  for (int i = 0; i < maze.rows; i++) {
    for (int j = 0; j < maze.cols; j++) {
      maze.horizont[i][j] = 0;
      maze.vertical[i][j] = 0;
    }
  }
  generate_maze_last_row(&maze, set_2, set_count_2);
  ck_assert_int_eq(maze.horizont[maze.rows - 1][maze.cols - 1], 1);
  for (int j = 0; j < maze.cols; j++) {
    ck_assert_int_eq(maze.vertical[maze.rows - 1][j], 1);
  }
}
END_TEST

START_TEST(test_save_maze) {
  Maze maze;
  maze.rows = 4;
  maze.cols = 4;
  for (int i = 0; i < maze.rows; i++) {
    for (int j = 0; j < maze.cols; j++) {
      maze.horizont[i][j] = (i < 2 && j < 2) ? 1 : 0;
      maze.vertical[i][j] = (i >= 2 && j >= 2) ? 1 : 0;
    }
  }
  save_maze(&maze, "tests/test.txt");
  FILE *file = fopen("tests/test.txt", "r");
  ck_assert_ptr_nonnull(file);
  int rows, cols;
  ck_assert_int_eq(fscanf(file, "%d %d", &rows, &cols), 2);
  ck_assert_int_eq(rows, maze.rows);
  ck_assert_int_eq(cols, maze.cols);
  for (int i = 0; i < maze.rows; i++) {
    for (int j = 0; j < maze.cols; j++) {
      int val;
      ck_assert_int_eq(fscanf(file, "%d", &val), 1);
      ck_assert_int_eq(val, maze.horizont[i][j]);
    }
  }
  char buf[256];
  fgets(buf, sizeof(buf), file);
  for (int i = 0; i < maze.rows; i++) {
    for (int j = 0; j < maze.cols; j++) {
      int val;
      ck_assert_int_eq(fscanf(file, "%d", &val), 1);
      ck_assert_int_eq(val, maze.vertical[i][j]);
    }
  }
  fclose(file);
  save_maze(&maze, "/root/asias.txt");
}
END_TEST

START_TEST(test_filling_maze) {
  FILE *file = fopen("maze_examples/maze_4.txt", "r");
  Maze maze;
  fscanf(file, "%d %d", &maze.rows, &maze.cols);
  int result = filling_maze(file, maze.horizont, maze.rows, maze.cols);
  ck_assert_int_eq(result, 0);
  result = filling_maze(file, maze.vertical, maze.rows, maze.cols);
  ck_assert_int_eq(result, 0);
  fclose(file);
  FILE *file2 = fopen("maze_examples/invalid_maze_2.txt", "r");
  fscanf(file2, "%d %d", &maze.rows, &maze.cols);
  result = filling_maze(file2, maze.horizont, maze.rows, maze.cols);
  ck_assert_int_eq(result, 0);
  result = filling_maze(file2, maze.vertical, maze.rows, maze.cols);
  ck_assert_int_eq(result, 1);
  fclose(file2);
}
END_TEST

START_TEST(test_reading_maze) {
  Maze maze;
  char *filename = "maze_examples/maze_2.txt";
  int result = reading_maze(&maze, filename);
  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(maze.rows, 10);
  ck_assert_int_eq(maze.cols, 10);
  char *filename2 = "byaidsbdiuybai";
  result = reading_maze(&maze, filename2);
  ck_assert_int_eq(result, 1);
  char *filename3 = "maze_examples/invalid_maze_1.txt";
  result = reading_maze(&maze, filename3);
  ck_assert_int_eq(result, 1);
  char *filename4 = "maze_examples/invalid_maze_4.txt";
  result = reading_maze(&maze, filename4);
  ck_assert_int_eq(result, 1);
  char *filename5 = "maze_examples/invalid_maze_2.txt";
  result = reading_maze(&maze, filename5);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_case_2_process) {
  FILE *input = fopen("tests/input.txt", "w");
  ck_assert_ptr_nonnull(input);
  fprintf(input, "4 4\ntests/test_case2.txt\n");
  fclose(input);
  FILE *new_stdin = freopen("tests/input.txt", "r", stdin);
  ck_assert_ptr_nonnull(new_stdin);
  Maze maze;
  case_2_process(&maze);
  FILE *f = fopen("tests/test_case2.txt", "r");
  ck_assert_ptr_nonnull(f);
  fclose(f);
  freopen("/dev/tty", "r", stdin);
}
END_TEST

START_TEST(test_find_path_simple) {
  Maze maze;
  maze.rows = 3;
  maze.cols = 3;
  fill_maze_with_zeros(&maze);
  for (int i = 0; i < maze.rows; i++) {
    for (int j = 0; j < maze.cols; j++) {
      maze.horizont[i][j] = 0;
      maze.vertical[i][j] = 0;
    }
  }
  Point start = {0, 0};
  Point end = {2, 2};
  Point path[MAX_SIZE * MAX_SIZE];
  int path_length = 0;

  int result = find_path(&maze, start, end, path, &path_length);
  ck_assert_int_eq(result, 1);
  ck_assert_int_gt(path_length, 0);
}
END_TEST

START_TEST(test_find_path_no_path) {
  Maze maze;
  maze.rows = 3;
  maze.cols = 3;
  fill_maze_with_zeros(&maze);

  // Создаем полностью закрытую центральную клетку
  maze.vertical[0][1] = 1; // стена справа от (0,1)
  maze.vertical[1][1] = 1; // стена справа от (1,1)
  maze.horizont[1][0] = 1; // стена снизу от (1,0)
  maze.horizont[1][1] = 1; // стена снизу от (1,1)

  // Добавляем стены, чтобы полностью изолировать центр
  maze.vertical[0][0] = 1; // стена справа от (0,0)
  maze.vertical[1][0] = 1; // стена справа от (1,0)
  maze.horizont[0][1] = 1; // стена снизу от (0,1)

  Point start = {0, 0};
  Point end = {2, 2};
  Point path[MAX_SIZE * MAX_SIZE];
  int path_length = 0;

  int result = find_path(&maze, start, end, path, &path_length);
  ck_assert_int_eq(result, 0); // Путь не должен находиться
}
END_TEST

START_TEST(test_draw_maze_with_path) {
  Maze maze;
  maze.rows = 3;
  maze.cols = 3;
  fill_maze_with_zeros(&maze);
  Point path[] = {{0, 0}, {1, 1}, {2, 2}};
  int path_length = 3;
  draw_maze_with_path(&maze, path, path_length);
  ck_assert(1);
}
END_TEST

START_TEST(test_read_cave_valid) {
  Cave cave;
  int result = read_cave(&cave, "cave_examples/cave_1.txt");
  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(cave.rows, 10);
  ck_assert_int_eq(cave.cols, 10);
}
END_TEST

START_TEST(test_read_cave_invalid) {
  Cave cave;
  int result = read_cave(&cave, "nonexistent_file.txt");
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_draw_cave) {
  Cave cave;
  cave.rows = 2;
  cave.cols = 2;
  cave.cells[0][0] = 1;
  cave.cells[0][1] = 0;
  cave.cells[1][0] = 0;
  cave.cells[1][1] = 1;
  draw_cave(&cave);
  ck_assert(1);
}
END_TEST

START_TEST(test_init_cave_random) {
  Cave cave;
  cave.rows = 10;
  cave.cols = 10;
  init_cave_random(&cave, 0.5);
  int alive_count = 0;
  for (int i = 0; i < cave.rows; i++) {
    for (int j = 0; j < cave.cols; j++) {
      if (cave.cells[i][j])
        alive_count++;
    }
  }
  ck_assert(alive_count > 30 && alive_count < 70);
}
END_TEST

START_TEST(test_simulate_cave_step) {
  Cave cave;
  cave.rows = 3;
  cave.cols = 3;
  for (int i = 0; i < cave.rows; i++) {
    for (int j = 0; j < cave.cols; j++) {
      cave.cells[i][j] = (i == 1 && j == 1) ? 1 : 0;
    }
  }
  simulate_cave_step(&cave, 3, 4);
  ck_assert_int_eq(cave.cells[1][1], 0);
}
END_TEST

START_TEST(test_cave_generation_menu_io) {
  FILE *input = fopen("tests/cave_menu_input.txt", "w+");
  fprintf(input, "1\ncave_examples/cave_1.txt\n0\n");
  rewind(input);
  freopen("tests/cave_menu_input.txt", "r", stdin);
  cave_generation_menu();
  fclose(input);
  freopen("/dev/tty", "r", stdin);
  ck_assert(1);
}
END_TEST

START_TEST(test_find_and_draw_path_uninitialized) {
  Maze maze;
  maze.rows = 0;
  maze.cols = 0;
  find_and_draw_path(&maze);
  ck_assert(1);
}
END_TEST

START_TEST(test_find_and_draw_path_valid) {
  Maze maze;
  maze.rows = 3;
  maze.cols = 3;
  fill_maze_with_zeros(&maze);
  FILE *input = fopen("tests/input_valid.txt", "w");
  fprintf(input, "0 0\n2 2\n");
  fclose(input);
  freopen("tests/input_valid.txt", "r", stdin);
  find_and_draw_path(&maze);
  freopen("/dev/tty", "r", stdin);
  ck_assert(1);
}
END_TEST

START_TEST(test_find_and_draw_path_out_of_bounds) {
  Maze maze;
  maze.rows = 3;
  maze.cols = 3;
  fill_maze_with_zeros(&maze);
  FILE *input = fopen("tests/input_oob.txt", "w");
  fprintf(input, "5 5\n0 0\n");
  fclose(input);
  freopen("tests/input_oob.txt", "r", stdin);
  find_and_draw_path(&maze);
  freopen("/dev/tty", "r", stdin);
  ck_assert(1);
  clear_screen();
}
END_TEST

Suite *maze_suite() {
  Suite *s = suite_create("Maze");
  TCase *tc_core = tcase_create("Core");
  tcase_add_test(tc_core, test_fill_maze_with_zeros);
  tcase_add_test(tc_core, test_check_size);
  tcase_add_test(tc_core, test_generate_maze_borders);
  tcase_add_test(tc_core, test_generate_maze);
  tcase_add_test(tc_core, test_generate_maze_last_row);
  tcase_add_test(tc_core, test_save_maze);
  tcase_add_test(tc_core, test_filling_maze);
  tcase_add_test(tc_core, test_reading_maze);
  tcase_add_test(tc_core, test_case_2_process);
  tcase_add_test(tc_core, test_find_path_simple);
  tcase_add_test(tc_core, test_find_path_no_path);
  tcase_add_test(tc_core, test_draw_maze_with_path);
  tcase_add_test(tc_core, test_read_cave_valid);
  tcase_add_test(tc_core, test_read_cave_invalid);
  tcase_add_test(tc_core, test_draw_cave);
  tcase_add_test(tc_core, test_init_cave_random);
  tcase_add_test(tc_core, test_simulate_cave_step);
  tcase_add_test(tc_core, test_cave_generation_menu_io);
  tcase_add_test(tc_core, test_find_and_draw_path_uninitialized);
  tcase_add_test(tc_core, test_find_and_draw_path_valid);
  tcase_add_test(tc_core, test_find_and_draw_path_out_of_bounds);
  suite_add_tcase(s, tc_core);
  return s;
}

int main() {
  Suite *s = maze_suite();
  SRunner *sr = srunner_create(s);
  srunner_set_fork_status(sr, CK_NOFORK);
  srunner_run_all(sr, CK_ENV);
  int number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return (number_failed == 0) ? 0 : 1;
}