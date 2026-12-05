#ifndef DAY_4_HPP
#define DAY_4_HPP

using matrix = std::vector<std::vector<char>>;

char getExpected(const char current);

bool searchUp () { return false; }

bool searchDown(const matrix& graph, size_t row, size_t col)
{
    char letter = graph[row][col];
    char expected = getExpected(letter);
    bool final = (expected == '!') && (letter == 'S');
    if (final) return true;

    size_t rowUp = (row != graph.size() - 1) ? row + 1 : row;
    size_t colUp = col;

    char nextLetter = graph[rowUp][colUp];
    //printf("Letter at: (%zu, %zu): %c\n", rowUp, colUp, nextLetter);

    if (nextLetter == expected)
        return searchDown(graph, rowUp, colUp);
    else return false;
}

bool searchLeft(const matrix& graph, size_t row, size_t col)
{
    char letter = graph[row][col];
    char expected = getExpected(letter);
    bool final = (expected == '!') && (letter == 'S');
    if (final) return true;

    size_t rowUp = row;
    size_t colUp = (col != 0) ? col - 1 : col;

    char nextLetter = graph[rowUp][colUp];
    //printf("Letter at: (%zu, %zu): %c\n", rowUp, colUp, nextLetter);

    if (nextLetter == expected)
        return searchLeft(graph, rowUp, colUp);
    else return false;
}

 bool searchRight(const matrix& graph, size_t row, size_t col)
 {
    char letter = graph[row][col];
    char expected = getExpected(letter);
    bool final = (expected == '!') && (letter == 'S');
    if (final) return true;

    size_t rowUp = row;
    size_t colUp = (col != graph[row].size() - 1) ? col + 1 : col;

    char nextLetter = graph[rowUp][colUp];
   // printf("Letter at: (%zu, %zu): %c\n", rowUp, colUp, nextLetter);

    if (nextLetter == expected)
        return searchRight(graph, rowUp, colUp);
    else return false;
 }

bool searchDiagUpLeft(const matrix& graph, size_t row, size_t col)
{
    char letter = graph[row][col];
    char expected = getExpected(letter);
    bool final = (expected == '!') && (letter == 'S');
    if (final) return true;

    size_t rowUp = (row != 0) ? row - 1 : row;
    size_t colUp = (col != 0) ? col - 1 : col;

    char nextLetter = graph[rowUp][colUp];
   // printf("Letter at: (%zu, %zu): %c\n", rowUp, colUp, nextLetter);

    if (nextLetter == expected)
        return searchDiagUpLeft(graph, rowUp, colUp);
    else return false;
}

bool searchDiagUpRight(const matrix& graph, size_t row, size_t col)
{
    char letter = graph[row][col];
    char expected = getExpected(letter);
    bool final = (expected == '!') && (letter == 'S');
    if (final) return true;

    size_t rowUp = (row != 0) ? row - 1 : row;
    size_t colUp = (col != graph[row].size() - 1) ? col + 1 : col;

    char nextLetter = graph[rowUp][colUp];
   // printf("Letter at: (%zu, %zu): %c\n", rowUp, colUp, nextLetter);

    if (nextLetter == expected)
        return searchDiagUpRight(graph, rowUp, colUp);
    else return false;
}

bool searchDiagDownLeft(const matrix& graph, size_t row, size_t col)
{
    char letter = graph[row][col];
    char expected = getExpected(letter);
    bool final = (expected == '!') && (letter == 'S');
    if (final) return true;

    size_t rowUp = (row != graph.size() - 1) ? row + 1 : row;
    size_t colUp = (col != 0) ? col - 1 : col;

    char nextLetter = graph[rowUp][colUp];
   // printf("Letter at: (%zu, %zu): %c\n", rowUp, colUp, nextLetter);

    if (nextLetter == expected)
        return searchDiagDownLeft(graph, rowUp, colUp);
    else return false;
}

bool searchDiagDownRight(const matrix& graph, size_t row, size_t col)
{
    char letter = graph[row][col];
    char expected = getExpected(letter);
    bool final = (expected == '!') && (letter == 'S');
    if (final) return true;

    size_t rowUp = (row != graph.size() - 1) ? row + 1 : row;
    size_t colUp = (col != graph[row].size() - 1) ? col + 1 : col;

    char nextLetter = graph[rowUp][colUp];
   // printf("Letter at: (%zu, %zu): %c\n", rowUp, colUp, nextLetter);

    if (nextLetter == expected)
        return searchDiagDownRight(graph, rowUp, colUp);
    else return false;
}

#endif//