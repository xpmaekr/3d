#include "my_ray.hpp"
#include "dependences.hpp"

// Луч задаётся только относительным углом; distance заполнится в update
// Конструктор: расстояние по умолчанию, номер колонки на экране
My_ray::My_ray(float local_relative_angle, int num):relative_angle(local_relative_angle){
    distance = 100;
    number = num;
}

// Рисует вертикальную колонку стены (режим 3D).
// Чем ближе стена, тем больше distance -> меньше high, колонка выше и шире.
// x — номер колонки, растянутый на всю ширину экрана.
void My_ray::render(float x_pl, float y_pl, float angle_pl){
    float high = coef * gridsize/distance; // высота колонки: ближе — выше
    DrawRectangle(screen_w * 1.0 / NUM_RAYS * number, (screen_h - high) / 2, screen_w * 1.0 / NUM_RAYS, high, WHITE);
}

// DDA по сетке: шагаем по клеткам карты, пока не упрёмся в стену.
// distance — расстояние в пикселях до пересечённой грани стены.
void My_ray::update(float x_pl, float y_pl, float angle_pl){
    float ray_angle = relative_angle + angle_pl;

    // Направление луча в координатах экрана (y вниз)
    float dir_x = cos(ray_angle);
    float dir_y = -sin(ray_angle);

    // Позиция игрока в координатах карты (клетки)
    float pos_x = x_pl / gridsize;
    float pos_y = y_pl / gridsize;

    int map_x = (int)pos_x;
    int map_y = (int)pos_y;

    // Сколько пройти вдоль луча, чтобы пересечь одну клетку по X / Y
    float delta_x = (dir_x == 0) ? 1e30f : fabsf(1.0f / dir_x);
    float delta_y = (dir_y == 0) ? 1e30f : fabsf(1.0f / dir_y);

    int step_x = (dir_x < 0) ? -1 : 1;
    int step_y = (dir_y < 0) ? -1 : 1;

    // Расстояние до ближайшей границы клетки по X / Y
    float side_dist_x = (dir_x < 0) ? (pos_x - map_x) * delta_x
                                    : (map_x + 1.0f - pos_x) * delta_x;
    float side_dist_y = (dir_y < 0) ? (pos_y - map_y) * delta_y
                                    : (map_y + 1.0f - pos_y) * delta_y;

    float dist = 0;

    // Идём по клеткам, пока не найдём стену или не выйдем за карту
    while (true){
        if (side_dist_x < side_dist_y){
            dist = side_dist_x;
            side_dist_x += delta_x;
            map_x += step_x;
        }
        else{
            dist = side_dist_y;
            side_dist_y += delta_y;
            map_y += step_y;
        }

        // Выход за границы карты считаем ударом в стену
        if (map_x < 0 || map_x >= countx || map_y < 0 || map_y >= county){
            break;
        }
        if (walls[map_y][map_x]){
            break;
        }
    }

    // dist в клетках -> в пикселях
    distance = dist * gridsize;
}
