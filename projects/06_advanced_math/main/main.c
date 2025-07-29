#include <stdio.h>
#include <math.h>
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define PI 3.14159265359
#define SQUARE_METERS_TO_RAI 1600.0

static const char *TAG = "ADVANCED_MATH";

typedef struct {
    char name[50];
    double length;
    double width;
    double height;
} shape_t;

void print_triangle_area(double base, double height) {
    double area = 0.5 * base * height;
    ESP_LOGI(TAG, "\n=== สามเหลี่ยม ===");
    ESP_LOGI(TAG, "พื้นที่: 0.5 × %.0f × %.0f = %.2f ตร.ม.", base, height, area);
}

void print_cone_volume(double radius, double height) {
    double volume = (1.0 / 3.0) * PI * radius * radius * height;
    ESP_LOGI(TAG, "\n=== ทรงกรวย ===");
    ESP_LOGI(TAG, "ปริมาตร: (1/3) × π × %.0f² × %.0f = %.2f ลบ.ม.", radius, height, volume);
}

void print_area_to_rai(double area_sqm) {
    double rai = area_sqm / SQUARE_METERS_TO_RAI;
    ESP_LOGI(TAG, "\n=== แปลงหน่วย ===");
    ESP_LOGI(TAG, "%.2f ตร.ม. = %.4f ไร่", area_sqm, rai);
}

void app_main(void) {
    ESP_LOGI(TAG, "🚀 เริ่มต้นโปรแกรมคณิตศาสตร์ขั้นสูง!");
    vTaskDelay(pdMS_TO_TICKS(500));

    // 🏟️ สนามฟุตบอล
    shape_t football_field = {
        .name = "สนามฟุตบอล",
        .length = 100.0,
        .width = 60.0,
        .height = 0.0
    };

    // 🏊‍♀️ สระน้ำกลม
    shape_t swimming_pool = {
        .name = "สระน้ำกลม",
        .length = 5.0, // รัศมี
        .height = 2.0
    };

    // 🎨 ASCII Art
    ESP_LOGI(TAG, "   🏟️     🏊‍♀️");
    ESP_LOGI(TAG, " ┌─────┐  ╭─────╮");
    ESP_LOGI(TAG, " │ ⚽  │  │ 💧💧 │");
    ESP_LOGI(TAG, " │     │  │     │");
    ESP_LOGI(TAG, " └─────┘  ╰─────╯\n");

    // === สนามฟุตบอล ===
    ESP_LOGI(TAG, "=== สนามฟุตบอล ===");
    double field_area = football_field.length * football_field.width;
    double field_perimeter = 2 * (football_field.length + football_field.width);
    ESP_LOGI(TAG, "พื้นที่: %.0f × %.0f = %.0f ตร.ม.", football_field.length, football_field.width, field_area);
    ESP_LOGI(TAG, "ปริเมตร: 2×(%.0f+%.0f) = %.0f ม.", football_field.length, football_field.width, field_perimeter);

    // === สระน้ำกลม ===
    ESP_LOGI(TAG, "\n=== สระน้ำกลม ===");
    double pool_surface = PI * swimming_pool.length * swimming_pool.length;
    double pool_volume = pool_surface * swimming_pool.height;
    ESP_LOGI(TAG, "พื้นที่ผิวน้ำ: π × %.0f² = %.2f ตร.ม.", swimming_pool.length, pool_surface);
    ESP_LOGI(TAG, "ปริมาตรน้ำ: π × %.0f² × %.0f = %.2f ลบ.ม.", swimming_pool.length, swimming_pool.height, pool_volume);

    // === สามเหลี่ยม ===
    print_triangle_area(10, 8);

    // === ทรงกรวย ===
    print_cone_volume(3, 7);

    // === แปลงหน่วย ===
    print_area_to_rai(field_area);
}