//Задание 1
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#define SIZE 6  

void generate_adjacency_matrix(int matrix[SIZE][SIZE]) {
    srand(time(NULL));

    for (int i = 0; i < SIZE; i++) {
        for (int j = i; j < SIZE; j++) {
            if (i == j) {
                matrix[i][j] = 0;
            }
            else {
                int random_value = rand() % 2;
                matrix[i][j] = random_value;
                matrix[j][i] = random_value;
            }
        }
    }
}

void print_matrix(int matrix[SIZE][SIZE]) {
    printf(" 1. Матрица смежности неориентированного графа:\n\n");

    printf("   ");
    for (int j = 0; j < SIZE; j++) {
        printf("%2d ", j + 1);
    }
    printf("\n");

    for (int i = 0; i < SIZE; i++) {
        printf("%2d|", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%2d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void find_special_vertices(int matrix[SIZE][SIZE]) {
    printf("\n 3. Поиск специальных вершин:\n");

    int isolated[SIZE] = { 0 };
    int pendant[SIZE] = { 0 };
    int dominant[SIZE] = { 0 };
    int isolated_count = 0;
    int pendant_count = 0;
    int dominant_count = 0;

    // Вычисляем степени вершин и находим специальные вершины
    for (int i = 0; i < SIZE; i++) {
        int degree = 0;
        for (int j = 0; j < SIZE; j++) {
            if (matrix[i][j] == 1) {
                degree++;
            }
        }

        // Изолированная вершина (степень 0)
        if (degree == 0) {
            isolated[isolated_count++] = i + 1;
        }
        // концевая вершина (степень 1)
        else if (degree == 1) {
            pendant[pendant_count++] = i + 1;
        }
        // Доминирующая вершина (связана со всеми остальными вершинами)
        if (degree == SIZE - 1) {
            dominant[dominant_count++] = i + 1;
        }
    }

    // Вывод результатов
    printf("Изолированные вершины (степень 0): ");
    if (isolated_count > 0) {
        for (int i = 0; i < isolated_count; i++) {
            printf("%d ", isolated[i]);
        }
    }
    else {
        printf("отсутствуют");
    }
    printf("\n");

    printf("Концевые вершины (степень 1): ");
    if (pendant_count > 0) {
        for (int i = 0; i < pendant_count; i++) {
            printf("%d ", pendant[i]);
        }
    }
    else {
        printf("отсутствуют");
    }
    printf("\n");

    printf("Доминирующие вершины (степень %d): ", SIZE - 1);
    if (dominant_count > 0) {
        for (int i = 0; i < dominant_count; i++) {
            printf("%d ", dominant[i]);
        }
    }
    else {
        printf("отсутствуют");
    }
    printf("\n");
}

void analyze_graph(int matrix[SIZE][SIZE]) {
    printf("\n 2.Анализ графа:\n");
    printf("Количество вершин: %d\n", SIZE);

    int edges = 0;
    int is_undirected = 1;

    // Подсчет ребер и проверка симметричности
    for (int i = 0; i < SIZE; i++) {
        for (int j = i + 1; j < SIZE; j++) {
            if (matrix[i][j] != matrix[j][i]) {
                is_undirected = 0;
            }
            if (matrix[i][j] == 1) {
                edges++;
            }
        }
    }

    printf("Количество ребер: %d\n", edges);
    printf("Тип графа: %s\n", is_undirected ? "неориентированный" : "ориентированный");

    // Вывод степеней вершин
    printf("\nСтепени вершин:\n");
    for (int i = 0; i < SIZE; i++) {
        int degree = 0;
        for (int j = 0; j < SIZE; j++) {
            if (matrix[i][j] == 1) {
                degree++;
            }
        }
        printf("Вершина %d: степень %d\n", i + 1, degree);
    }

    // Поиск специальных вершин
    find_special_vertices(matrix);
}

int main() {
    setlocale(LC_ALL, "Russian");

    int adjacency_matrix[SIZE][SIZE];

    generate_adjacency_matrix(adjacency_matrix);

    print_matrix(adjacency_matrix);

    analyze_graph(adjacency_matrix);

    return 0;
}

//Задание 2 :
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#define SIZE 6  


void generate_incidence_matrix(int matrix[SIZE][SIZE]) {
    srand(time(NULL));


    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            matrix[i][j] = 0;
        }
    }


    int edge_count = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = i + 1; j < SIZE && edge_count < SIZE; j++) {

            if (rand() % 2 == 1) {
                matrix[i][edge_count] = 1;
                matrix[j][edge_count] = 1;
                edge_count++;
            }
        }
    }


    if (edge_count == 0) {
        matrix[0][0] = 1;
        matrix[1][0] = 1;
    }
}

// Функция для вывода матрицы инцидентности
void print_incidence_matrix(int matrix[SIZE][SIZE]) {
    printf("1. Матрица инцидентности графа G:\n\n");

    printf("   ");
    for (int j = 0; j < SIZE; j++) {
        printf(" %c ", 'a' + j);  // a, b, c, d, e, f
    }
    printf("\n");

    for (int i = 0; i < SIZE; i++) {
        printf("%2d|", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%2d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Функция для подсчета количества ребер
int count_edges(int matrix[SIZE][SIZE]) {
    int edge_count = 0;
    for (int j = 0; j < SIZE; j++) {
        int has_edge = 0;
        for (int i = 0; i < SIZE; i++) {
            if (matrix[i][j] == 1) {
                has_edge = 1;
                break;
            }
        }
        if (has_edge) edge_count++;
    }
    return edge_count;
}


void analyze_graph_by_incidence(int matrix[SIZE][SIZE]) {
    printf("\n2. Анализ графа по матрице инцидентности:\n");

    // Размер графа = количество вершин = количество строк в матрице инцидентности
    int vertex_count = SIZE;
    int edge_count = count_edges(matrix);

    printf("Количество вершин: %d\n", vertex_count);
    printf("Количество ребер: %d\n", edge_count);


    int is_undirected = 1;
    for (int j = 0; j < SIZE; j++) {
        int vertex_count_in_edge = 0;
        for (int i = 0; i < SIZE; i++) {
            if (matrix[i][j] == 1) {
                vertex_count_in_edge++;
            }
        }

        if (vertex_count_in_edge > 0 && vertex_count_in_edge != 2) {
            is_undirected = 0;
            break;
        }
    }
    printf("Тип графа: %s\n", is_undirected ? "неориентированный" : "ориентированный");
}


void calculate_degrees(int matrix[SIZE][SIZE]) {
    printf("\nСтепени вершин:\n");
    for (int i = 0; i < SIZE; i++) {
        int degree = 0;
        for (int j = 0; j < SIZE; j++) {
            if (matrix[i][j] == 1) {
                degree++;
            }
        }
        printf("Вершина %d: степень %d\n", i + 1, degree);
    }
}

// Функция для поиска специальных вершин по матрице инцидентности
void find_special_vertices(int matrix[SIZE][SIZE]) {
    printf("\n3. Поиск специальных вершин:\n");

    int isolated[SIZE] = { 0 };
    int pendant[SIZE] = { 0 };
    int dominant[SIZE] = { 0 };
    int isolated_count = 0;
    int pendant_count = 0;
    int dominant_count = 0;


    for (int i = 0; i < SIZE; i++) {
        int degree = 0;
        for (int j = 0; j < SIZE; j++) {
            if (matrix[i][j] == 1) {
                degree++;
            }
        }

        // Изолированная вершина (степень 0)
        if (degree == 0) {
            isolated[isolated_count++] = i + 1;
        }
        // концевая вершина (степень 1)
        else if (degree == 1) {
            pendant[pendant_count++] = i + 1;
        }
        // Доминирующая вершина (связана со всеми остальными вершинами)
        if (degree == SIZE - 1) {
            dominant[dominant_count++] = i + 1;
        }
    }


    printf("Изолированные вершины (степень 0): ");
    if (isolated_count > 0) {
        for (int i = 0; i < isolated_count; i++) {
            printf("%d ", isolated[i]);
        }
    }
    else {
        printf("отсутствуют");
    }
    printf("\n");

    printf("Концевые вершины (степень 1): ");
    if (pendant_count > 0) {
        for (int i = 0; i < pendant_count; i++) {
            printf("%d ", pendant[i]);
        }
    }
    else {
        printf("отсутствуют");
    }
    printf("\n");

    printf("Доминирующие вершины (степень %d): ", SIZE - 1);
    if (dominant_count > 0) {
        for (int i = 0; i < dominant_count; i++) {
            printf("%d ", dominant[i]);
        }
    }
    else {
        printf("отсутствуют");
    }
    printf("\n");
}

int main() {
    setlocale(LC_ALL, "Russian");

    int incidence_matrix[SIZE][SIZE];

    generate_incidence_matrix(incidence_matrix);

    print_incidence_matrix(incidence_matrix);

    analyze_graph_by_incidence(incidence_matrix);

    calculate_degrees(incidence_matrix);

    find_special_vertices(incidence_matrix);

    return 0;
}
