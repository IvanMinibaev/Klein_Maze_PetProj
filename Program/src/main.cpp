#include <cstdint>
#include <iostream>
#include "../minifb/include/MiniFB.h"
#include "game.h"
//#include <renderer.h>

// Размеры окна
const int WIDTH = 640;
const int HEIGHT = 480;

// Глобальные флаги для состояния клавиш (нужны для колбэка)
bool up = false, down = false, left = false, right = false;
bool game_is_running = true;

// Колбэк для клавиатуры - вызывается при каждом нажатии/отпускании клавиши
// key - код клавиши, isPressed - true (нажата) или false (отпущена)
void keyCallback(mfb_window *window, mfb_key key, mfb_key_mod mod, bool isPressed) {
    // Запоминаем состояние стрелок
    if (key == MFB_KB_KEY_UP) up = isPressed;
    if (key == MFB_KB_KEY_DOWN) down = isPressed;
    if (key == MFB_KB_KEY_LEFT) left = isPressed;
    if (key == MFB_KB_KEY_RIGHT) right = isPressed;
    // Выход по ESC
    if (key == MFB_KB_KEY_ESCAPE && isPressed) game_is_running = false;
}

int main() {

    Graphics gr(256, 256);

    mfb_window *window = mfb_open("Arrow Keys Game", WIDTH, HEIGHT);
    if (!window) {
        std::cerr << "Failed to open window!" << std::endl;
        //delete[] buffer;
        return -1;
    }

    mfb_set_keyboard_callback(window, keyCallback);

    //while (game_is_running)
    //{
    mfb_update(window, gr.buffer());
   // }

    mfb_close(window);
    return 0;
}
/*
    // 1. Создаем буфер для пикселей (массив цветов)
    // Каждый пиксель - 32-битное число в формате 0xAARRGGBB
    // AA - прозрачность (не используется), RR - красный, GG - зеленый, BB - синий
    uint32_t *buffer = new uint32_t[WIDTH * HEIGHT];
    
    // 2. Создаем окно
    // mfb_open(название_окна, ширина, высота) - возвращает указатель на окно
    mfb_window *window = mfb_open("Arrow Keys Game", WIDTH, HEIGHT);
    
    if (!window) {
        std::cerr << "Failed to open window!" << std::endl;
        delete[] buffer;
        return -1;
    }
    
    // 3. Устанавливаем колбэк для клавиатуры
    // Теперь при нажатии любой клавиши будет вызываться keyCallback
    mfb_set_keyboard_callback(window, keyCallback);
    
    std::cout << "Use ARROW KEYS to move the red square!" << std::endl;
    std::cout << "Press ESC to exit." << std::endl;
    
    // Позиция квадрата (по центру)
    float x = (WIDTH - 40) / 2.0f;
    float y = (HEIGHT - 40) / 2.0f;
    const float SPEED = 4.0f;
    
    // 4. Главный игровой цикл
    while (running) {
        // --- Логика движения ---
        // Проверяем флаги, которые установил колбэк
        if (up) y -= SPEED;
        if (down) y += SPEED;
        if (left) x -= SPEED;
        if (right) x += SPEED;
        
        // Не даем квадрату выйти за границы окна
        if (x < 0) x = 0;
        if (x > WIDTH - 40) x = WIDTH - 40;
        if (y < 0) y = 0;
        if (y > HEIGHT - 40) y = HEIGHT - 40;
        
        // --- Рендеринг ---
        // Заливаем экран белым цветом (0xFFFFFFFF = белый)
        for (int i = 0; i < WIDTH * HEIGHT; i++) {
            buffer[i] = 0xFFFFFFFF;
        }
        
        // Рисуем красный квадрат 40x40
        // Красный цвет: 0xFFFF0000 (FF - прозрачность, FF - красный, 00 - зеленый, 00 - синий)
        int sx = (int)x;
        int sy = (int)y;
        for (int row = sy; row < sy + 40; row++) {
            for (int col = sx; col < sx + 40; col++) {
                // Проверяем, что пиксель в пределах окна
                if (col >= 0 && col < WIDTH && row >= 0 && row < HEIGHT) {
                    buffer[row * WIDTH + col] = 0xFFFF0000;
                }
            }
        }
        
        // 5. Обновляем окно
        // mfb_update(окно, буфер_пикселей) - показывает буфер на экране
        mfb_update(window, buffer);
        
        // 6. Ждем синхронизации с монитором (60 FPS)
        // mfb_wait_sync(окно) - возвращает false, если окно закрыто
        if (!mfb_wait_sync(window)) {
            running = false;
        }
    }
    
    // 7. Освобождаем ресурсы
    delete[] buffer;      // Удаляем буфер пикселей
    mfb_close(window);    // Закрываем окно
    
    std::cout << "Exited!" << std::endl;
    return 0;
}
    */