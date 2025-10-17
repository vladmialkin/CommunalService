/* Программа предназначена для подсчета оплаты за коммунальные услуги.
Оплата расчитывается за:
- свет;
- воду(горячую и холодную).
*/

#include <stdio.h>
#include <stdlib.h>

#define LIGHT_CONST 3.30
#define COLD_WATER_CONST 65.77
#define HOT_WATER_CONST 312.50
#define DRAINAGE_CONST 51.62

void show_menu(void);
void light_calculation(float *light_price);
void water_calculation(float *water_price);
void all_calculation(float *light_price, float *water_price);
void history_calculation(void);

int main(void)
{
    float total_price = 0.0, light_price = 0.0, water_price = 0.0;

    while (1)
    {
        int menu;
        char now_month[12];
        char old_month[12];

        show_menu();
        if (scanf("%d", &menu) != 1)
        {
            perror("Введите верное значение.");
            continue;
        }
        switch(menu)
        {

            case 1:
                printf("Месяц: ");
                scanf("%s", now_month);
                printf("Предыдущий месяц: ");
                scanf("%s", old_month); 

                light_calculation(&light_price);
                printf("Оплата за свет: %.2f\n", light_price); 
                break;
            case 2: 
                printf("Месяц: ");
                scanf("%s", now_month);
                printf("Предыдущий месяц: ");
                scanf("%s", old_month);

                water_calculation(&water_price);
                printf("Оплата за воду: %.2f\n", water_price); 
                break;
            case 3:
                printf("Месяц: ");
                scanf("%s", now_month);
                printf("Предыдущий месяц: ");
                scanf("%s", old_month);

                all_calculation(&light_price, &water_price);
                printf("Оплата за свет: %.2f\n", light_price); 
                printf("Оплата за воду: %.2f\n", water_price);
                printf("Общая сумма оплаты: %.2f\n", light_price + water_price);
                break;
            case 4: 
                history_calculation(); 
                break;
            case 5: 
                return 0;
            default:
                printf("Введено не верное значение.\n");
                continue;
        }
    }
    return 0;
}

void show_menu(void)
{
    printf("1) Рассчитать оплату за свет.\n"
        "2) Рассчитать оплату за воду.\n"
        "3) Рассчитать опталу за все услуги.\n"
        "4) История рассчетов.\n"
        "5) Выход.\n");
}

void light_calculation(float *light_price)
{
    int data_old;
    int data_now;
    
    printf("Данные по свету за предыдущий месяц: ");
    scanf("%d", &data_old);
    printf("Данные по свету за текущий месяц: ");
    scanf("%d", &data_now);
    
    *light_price = (data_now - data_old) * LIGHT_CONST;
}

void water_calculation(float *water_price)
{
    int cold_data_old;
    int cold_data_now;
    int hot_data_old;
    int hot_data_now;

    printf("Данные по холодной воде за предыдущий месяц: ");
    scanf("%d", &cold_data_old);
    printf("Данные по холодной воде за предыдущий месяц: ");
    scanf("%d", &cold_data_now);
    printf("Данные по горячей воде за предыдущий месяц: ");
    scanf("%d", &hot_data_old);
    printf("Данные по горячей воде за предыдущий месяц: ");
    scanf("%d", &hot_data_now);
    printf("\n");

    int cub_cold_water = (cold_data_now - cold_data_old);
    float cold_water_price = cub_cold_water * COLD_WATER_CONST;

    int cub_hot_water = (hot_data_now - hot_data_old);
    float hot_water_price = cub_hot_water * HOT_WATER_CONST;

    float drainage_water_price = (cub_cold_water + cub_hot_water) * DRAINAGE_CONST;

    *water_price = cold_water_price + hot_water_price + drainage_water_price;
    printf("Оплата за холодную воду %d куб.: %0.2f\n", cub_cold_water, cold_water_price);
    printf("Оплата за горячую воду %d куб.: %0.2f\n", cub_hot_water, hot_water_price);
    printf("Оплата за водоотведение %d куб.: %0.2f\n", cub_cold_water + cub_hot_water, drainage_water_price);
}

void all_calculation(float *light_price, float *water_price)
{
    light_calculation(light_price);
    water_calculation(water_price);
}

void history_calculation(void)
{
    printf("В разработке.\n");
}