#ifndef SERVER_H
#define SERVER_H

#include <cstdlib>
#include <iostream>
#include <vector>

/*
 * You may need to define some global variables for the information of the game map here.
 * Although we don't encourage to use global variables in real cpp projects, you may have to use them because the use of
 * class is not taught yet. However, if you are member of A-class or have learnt the use of cpp class, member functions,
 * etc., you're free to modify this structure.
 */
int rows;         // The count of rows of the game map. You MUST NOT modify its name.
int columns;      // The count of columns of the game map. You MUST NOT modify its name.
int total_mines;  // The count of mines of the game map. You MUST NOT modify its name. You should initialize this
                  // variable in function InitMap. It will be used in the advanced task.
int game_state;  // The state of the game, 0 for continuing, 1 for winning, -1 for losing. You MUST NOT modify its name.

// Additional global variables for game state
char** map;       // The actual map with mines
bool** visited;   // Whether each cell has been visited
bool** marked;    // Whether each cell has been marked
int visit_count;  // Number of visited non-mine cells
int marked_mine_count;  // Number of correctly marked mines

/**
 * @brief The definition of function InitMap()
 *
 * @details This function is designed to read the initial map from stdin. For example, if there is a 3 * 3 map in which
 * mines are located at (0, 1) and (1, 2) (0-based), the stdin would be
 *     3 3
 *     .X.
 *     ...
 *     ..X
 * where X stands for a mine block and . stands for a normal block. After executing this function, your game map
 * would be initialized, with all the blocks unvisited.
 */
void InitMap() {
  std::cin >> rows >> columns;
  // TODO (student): Implement me!
  total_mines = 0;
  game_state = 0;

  // Allocate memory for the map
  map = new char*[rows];
  visited = new bool*[rows];
  marked = new bool*[rows];

  for (int i = 0; i < rows; i++) {
    map[i] = new char[columns];
    visited[i] = new bool[columns];
    marked[i] = new bool[columns];

    // Read each row
    for (int j = 0; j < columns; j++) {
      std::cin >> map[i][j];
      visited[i][j] = false;
      marked[i][j] = false;
      if (map[i][j] == 'X') {
        total_mines++;
      }
    }
  }

  // Initialize counters
  visit_count = 0;
  marked_mine_count = 0;
}

/**
 * @brief The definition of function VisitBlock(int, int)
 *
 * @details This function is designed to visit a block in the game map. We take the 3 * 3 game map above as an example.
 * At the beginning, if you call VisitBlock(0, 0), the return value would be 0 (game continues), and the game map would
 * be
 *     1??
 *     ???
 *     ???
 * If you call VisitBlock(0, 1) after that, the return value would be -1 (game ends and the players loses) , and the
 * game map would be
 *     1X?
 *     ???
 *     ???
 * If you call VisitBlock(0, 2), VisitBlock(2, 0), VisitBlock(1, 2) instead, the return value of the last operation
 * would be 1 (game ends and the player wins), and the game map would be
 *     1@1
 *     122
 *     01@
 *
 * @param r The row coordinate (0-based) of the block to be visited.
 * @param c The column coordinate (0-based) of the block to be visited.
 *
 * @note You should edit the value of game_state in this function. Precisely, edit it to
 *    0  if the game continues after visit that block, or that block has already been visited before.
 *    1  if the game ends and the player wins.
 *    -1 if the game ends and the player loses.
 *
 * @note For invalid operation, you should not do anything.
 */
void VisitBlock(int r, int c) {
  // Check for invalid coordinates
  if (r < 0 || r >= rows || c < 0 || c >= columns) return;

  // If already visited or marked, do nothing
  if (visited[r][c] || marked[r][c]) return;

  // If it's a mine, game over
  if (map[r][c] == 'X') {
    visited[r][c] = true;
    game_state = -1;
    return;
  }

  // Visit the cell and count adjacent mines
  visited[r][c] = true;
  visit_count++;

  // Count adjacent mines
  int mine_count = 0;
  for (int dr = -1; dr <= 1; dr++) {
    for (int dc = -1; dc <= 1; dc++) {
      if (dr == 0 && dc == 0) continue;
      int nr = r + dr;
      int nc = c + dc;
      if (nr >= 0 && nr < rows && nc >= 0 && nc < columns) {
        if (map[nr][nc] == 'X') {
          mine_count++;
        }
      }
    }
  }

  // Store the mine count in the map (overwrite '.' with digit character)
  map[r][c] = '0' + mine_count;

  // If no adjacent mines, auto-explore adjacent cells
  if (mine_count == 0) {
    for (int dr = -1; dr <= 1; dr++) {
      for (int dc = -1; dc <= 1; dc++) {
        if (dr == 0 && dc == 0) continue;
        int nr = r + dr;
        int nc = c + dc;
        if (nr >= 0 && nr < rows && nc >= 0 && nc < columns && !visited[nr][nc] && !marked[nr][nc]) {
          VisitBlock(nr, nc);
        }
      }
    }
  }

  // Check for victory
  if (visit_count == rows * columns - total_mines) {
    game_state = 1;
  }
}

/**
 * @brief The definition of function MarkMine(int, int)
 *
 * @details This function is designed to mark a mine in the game map.
 * If the block being marked is a mine, show it as "@".
 * If the block being marked isn't a mine, END THE GAME immediately. (NOTE: This is not the same rule as the real
 * game) And you don't need to
 *
 * For example, if we use the same map as before, and the current state is:
 *     1?1
 *     ???
 *     ???
 * If you call MarkMine(0, 1), you marked the right mine. Then the resulting game map is:
 *     1@1
 *     ???
 *     ???
 * If you call MarkMine(1, 0), you marked the wrong mine(There's no mine in grid (1, 0)).
 * The game_state would be -1 and game ends immediately. The game map would be:
 *     1?1
 *     X??
 *     ???
 * This is different from the Minesweeper you've played. You should beware of that.
 *
 * @param r The row coordinate (0-based) of the block to be marked.
 * @param c The column coordinate (0-based) of the block to be marked.
 *
 * @note You should edit the value of game_state in this function. Precisely, edit it to
 *    0  if the game continues after visit that block, or that block has already been visited before.
 *    1  if the game ends and the player wins.
 *    -1 if the game ends and the player loses.
 *
 * @note For invalid operation, you should not do anything.
 */
void MarkMine(int r, int c) {
  // Check for invalid coordinates
  if (r < 0 || r >= rows || c < 0 || c >= columns) return;

  // If already visited or marked, do nothing
  if (visited[r][c] || marked[r][c]) return;

  // Mark the cell
  marked[r][c] = true;

  // If it's not a mine, game over
  if (map[r][c] != 'X') {
    game_state = -1;
    return;
  }

  // Correctly marked a mine
  marked_mine_count++;

  // Check for victory
  if (visit_count == rows * columns - total_mines) {
    game_state = 1;
  }
}

/**
 * @brief The definition of function AutoExplore(int, int)
 *
 * @details This function is designed to auto-visit adjacent blocks of a certain block.
 * See README.md for more information
 *
 * For example, if we use the same map as before, and the current map is:
 *     ?@?
 *     ?2?
 *     ??@
 * Then auto explore is available only for block (1, 1). If you call AutoExplore(1, 1), the resulting map will be:
 *     1@1
 *     122
 *     01@
 * And the game ends (and player wins).
 */
void AutoExplore(int r, int c) {
  // Check for invalid coordinates
  if (r < 0 || r >= rows || c < 0 || c >= columns) return;

  // Can only auto-explore visited non-mine cells
  if (!visited[r][c] || map[r][c] == 'X') return;

  // Get the mine count of this cell
  int cell_mine_count = map[r][c] - '0';

  // Count marked mines around this cell
  int marked_count = 0;
  std::vector<std::pair<int, int>> unmarked_neighbors;

  for (int dr = -1; dr <= 1; dr++) {
    for (int dc = -1; dc <= 1; dc++) {
      if (dr == 0 && dc == 0) continue;
      int nr = r + dr;
      int nc = c + dc;
      if (nr >= 0 && nr < rows && nc >= 0 && nc < columns) {
        if (marked[nr][nc]) {
          marked_count++;
        } else if (!visited[nr][nc]) {
          unmarked_neighbors.push_back({nr, nc});
        }
      }
    }
  }

  // If marked mines equal the cell's mine count, visit all unmarked neighbors
  if (marked_count == cell_mine_count) {
    for (auto& neighbor : unmarked_neighbors) {
      VisitBlock(neighbor.first, neighbor.second);
      if (game_state != 0) return;  // Game ended
    }
  }
}

/**
 * @brief The definition of function ExitGame()
 *
 * @details This function is designed to exit the game.
 * It outputs a line according to the result, and a line of two integers, visit_count and marked_mine_count,
 * representing the number of blocks visited and the number of marked mines taken respectively.
 *
 * @note If the player wins, we consider that ALL mines are correctly marked.
 */
void ExitGame() {
  // TODO (student): Implement me!
  if (game_state == 1) {
    std::cout << "YOU WIN!" << std::endl;
    // When winning, all mines are considered marked
    std::cout << visit_count << " " << total_mines << std::endl;
  } else {
    std::cout << "GAME OVER!" << std::endl;
    std::cout << visit_count << " " << marked_mine_count << std::endl;
  }

  // Clean up memory
  for (int i = 0; i < rows; i++) {
    delete[] map[i];
    delete[] visited[i];
    delete[] marked[i];
  }
  delete[] map;
  delete[] visited;
  delete[] marked;

  exit(0);  // Exit the game immediately
}

/**
 * @brief The definition of function PrintMap()
 *
 * @details This function is designed to print the game map to stdout. We take the 3 * 3 game map above as an example.
 * At the beginning, if you call PrintMap(), the stdout would be
 *    ???
 *    ???
 *    ???
 * If you call VisitBlock(2, 0) and PrintMap() after that, the stdout would be
 *    ???
 *    12?
 *    01?
 * If you call VisitBlock(0, 1) and PrintMap() after that, the stdout would be
 *    ?X?
 *    12?
 *    01?
 * If the player visits all blocks without mine and call PrintMap() after that, the stdout would be
 *    1@1
 *    122
 *    01@
 * (You may find the global variable game_state useful when implementing this function.)
 *
 * @note Use std::cout to print the game map, especially when you want to try the advanced task!!!
 */
void PrintMap() {
  // If game is won, show all mines as @
  if (game_state == 1) {
    for (int i = 0; i < rows; i++) {
      for (int j = 0; j < columns; j++) {
        if (map[i][j] == 'X') {
          std::cout << '@';
        } else {
          std::cout << map[i][j];
        }
      }
      std::cout << std::endl;
    }
    return;
  }

  // Normal game state
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < columns; j++) {
      if (marked[i][j]) {
        if (map[i][j] == 'X') {
          std::cout << '@';
        } else {
          // Marked a non-mine, but game should have ended
          std::cout << 'X';
        }
      } else if (visited[i][j]) {
        if (map[i][j] == 'X') {
          std::cout << 'X';
        } else {
          std::cout << map[i][j];
        }
      } else {
        std::cout << '?';
      }
    }
    std::cout << std::endl;
  }
}

#endif
