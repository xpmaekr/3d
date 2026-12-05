#include "player.hpp"
#include "dependences.hpp"
#include "conf.hpp"
#include <math.h>

// Игрок стартует в центре поля, смотрит вправо (angle = 0)
Player::Player(){
    x_pl = screen_w/2;
    y_pl = screen_h/2;

    vis_pl = 80;
    angle = 0;

    float relative_angle = -FOV / 2;

    // Создаём лучи: первый смотрит на пол-FOV влево, дальше по всему углу обзора
    for (int i = 0; i < NUM_RAYS; i++){
        My_rays.push_back(My_ray(relative_angle,i));
        relative_angle += DELTA_RAY_ANGLE;
    }

    // Начальный расчёт расстояний до стен
    for (My_ray &my_ray : My_rays){
        my_ray.update(x_pl, y_pl, angle);
    }
}

// Рисует игрока точкой и жёлтым лучом направление взгляда.
// В raylib ось Y направлена вниз, поэтому y уменьшается.
void Player::render(){
    for (My_ray &my_ray : My_rays){
        my_ray.render(x_pl,y_pl,angle);
    }

}

// Управление: A/D — поворот, W — движение вперёд по направлению взгляда
void Player::update(){
    if(IsKeyDown(KEY_D)){
        angle-=0.03;
    }
    if(IsKeyDown(KEY_A)){
        angle+=0.03;
    }
    // W — шаг вперёд по направлению взгляда (cos/sin дают компоненты вектора)
    if(IsKeyDown(KEY_W)){
        x_pl += cos(angle) * speed;
        y_pl -= sin(angle) * speed;
    }

    // После движения пересчитываем расстояние каждого луча до стены
    for (My_ray &my_ray : My_rays){
        my_ray.update(x_pl, y_pl, angle);
    }
}