#include <stdio.h>
#include <stdlib.h>
#include <math.h>


 /**
 * @brief Получить от пользователя число типа int
 * @return Число от пользователя
 */
int get_int(void);

 /**
 * @brief Получить от пользователя число типа double
 * @return Число от пользователя
 */
double get_double(void);

 /**
 * @brief Вычисляет следующий элемент суммы рекуррентным способом
 * @param last Предыдущий элемент суммы
 * @param k Номер текущего элемента суммы
 * @return Следующий элемент суммы
 */
double calculate_next(const double last, const int previous_index);

 /**
 * @brief Вычислить сумму первых n членов последовательности (k=1,2,3,...,n) рекуррентным способом
 * @param n Количество элементов суммы
 * @return Вычисленное значение
 */
double calculate_sum_n(const double n);

 /**
 * @brief Вычислить сумму всех членов последовательности, по модулю не меньших заданного epsilon рекуррентным способом
 * @param epsilon точность вычисления, т.е. минимальный по модулю элемент последовательности который будет суммироваться
 * @return Вычисленное значение
 */
double calculate_sum_epsilon(const double epsilon);

 /**
 * @brief Завершить выполнение программы и вывести ошибку
 * @param message Сообщение об ошибке
 */
void exit_with_message(const char *message);

 /**
 * @brief Начало выполнения программы
 * @return Если всё прошло учпешно, то 0, если пользователь ввёл неправильное число, то 1
 */
int main(void) {
    printf("Enter count: ");
    int n = get_int();
    if (n <= 0) {
        exit_with_message("Count should be >0");
    }
    printf("Enter precision: ");
    double epsilon = get_double();
    if (epsilon <= 0.0) {
        exit_with_message("Precision should be >0");
    }

    printf("=================\n");
    printf("Sum of %d elements:\n\t%.32lf\nSum of elements with precision of %.32lf:\n\t%.32lf\n", n, calculate_sum_n(n), epsilon, calculate_sum_epsilon(epsilon));
    printf("=================\n");
    printf("ADDITIONAL TASK(var 9):\n");
    for (unsigned short i = 1000u; i < 9999u; i++) {
        if (
            (i / 1000u + i % 10u == i % 1000u / 100u + i % 100u / 10u)
            &&
            (i % 6 == 0 && i % 27 == 0)
        ) printf("\t%u\n", i);
    }

    return 0;
}

int get_int(void) {
    int ret = 0;
    if (scanf("%d", &ret) != 1) exit_with_message("Cant get int");
    return ret;
}

double get_double(void) {
    double ret = 0.0;
    if (scanf("%lf", &ret) != 1) exit_with_message("Cant get double");
    return ret;
}

double calculate_next(const double last, const int previous_index) {
    return -last / ((2.0 * previous_index + 1.0) *
                   (2.0 * previous_index));
}

double calculate_sum_n(const double n) {
    double last = 1.0L;
    double sum = last;
    int k = 1;
    while (k++ < n) {
        last = calculate_next(last, k);
        sum += last;
    }
    return sum;
}

double calculate_sum_epsilon(const double epsilon) {
    double last = 1.0;
    double sum = 0.0;
    int previous_index = 1;

    while (fabs(last) >= epsilon) {
        sum += last;
        last = calculate_next(last, previous_index);
        ++previous_index;
    }

    return sum;
}

void exit_with_message(const char *message) {
    if (message != NULL) {
        printf("ERROR: %s\n", message);
    }
    exit(1);
}
