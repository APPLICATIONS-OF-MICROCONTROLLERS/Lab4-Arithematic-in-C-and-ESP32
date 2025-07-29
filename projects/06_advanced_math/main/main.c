#include <stdio.h>
#include <math.h>
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "ADVANCED_MATH";

#define PI 3.14159265359
#define SQUARE_METERS_TO_RAI 1600.0

typedef struct {
    char name[50];
    double length;
    double width;
    double height;
} shape_t;

void calculate_rectangle(shape_t shape) {
    double area = shape.length * shape.width;
    double perimeter = 2 * (shape.length + shape.width);
    double area_in_rai = area / SQUARE_METERS_TO_RAI;

    ESP_LOGI(TAG, "\n╔════════════ %s ════════════╗", shape.name);
    ESP_LOGI(TAG, "║ 📏 ยาว: %.2f ม.", shape.length);
    ESP_LOGI(TAG, "║ 📏 กว้าง: %.2f ม.", shape.width);
    ESP_LOGI(TAG, "║ 📐 พื้นที่: %.2f ตร.ม.", area);
    ESP_LOGI(TAG, "║ 🔄 ปริเมตร: %.2f ม.", perimeter);
    ESP_LOGI(TAG, "║ 🌾 เท่ากับ: %.4f ไร่", area_in_rai);
    ESP_LOGI(TAG, "╚══════════════════════════════╝");
}

void calculate_circle(shape_t shape) {
    double radius = shape.length;
    double surface_area = PI * radius * radius;
    double circumference = 2 * PI * radius;
    double volume = surface_area * shape.height;

    ESP_LOGI(TAG, "\n╔════════════ %s ════════════╗", shape.name);
    ESP_LOGI(TAG, "║ 📏 รัศมี: %.2f ม.", radius);
    ESP_LOGI(TAG, "║ 📏 ลึก: %.2f ม.", shape.height);
    ESP_LOGI(TAG, "║ 🌊 พื้นที่ผิวน้ำ: %.2f ตร.ม.", surface_area);
    ESP_LOGI(TAG, "║ ⭕ เส้นรอบวง: %.2f ม.", circumference);
    ESP_LOGI(TAG, "║ 💧 ปริมาตรน้ำ: %.2f ลบ.ม.", volume);
    ESP_LOGI(TAG, "╚══════════════════════════════╝");
}

void calculate_box(shape_t shape) {
    double volume = shape.length * shape.width * shape.height;
    double surface_area = 2 * (shape.length * shape.width +
                               shape.width * shape.height +
                               shape.length * shape.height);

    ESP_LOGI(TAG, "\n╔════════════ %s ════════════╗", shape.name);
    ESP_LOGI(TAG, "║ 📏 ยาว: %.2f ซม.", shape.length);
    ESP_LOGI(TAG, "║ 📏 กว้าง: %.2f ซม.", shape.width);
    ESP_LOGI(TAG, "║ 📏 สูง: %.2f ซม.", shape.height);
    ESP_LOGI(TAG, "║ 📦 ปริมาตร: %.2f ลบ.ซม.", volume);
    ESP_LOGI(TAG, "║ 🎀 ผิวกล่อง: %.2f ตร.ซม.", surface_area);
    ESP_LOGI(TAG, "║ 📐 เท่ากับ: %.6f ลิตร", volume / 1000.0);
    ESP_LOGI(TAG, "╚══════════════════════════════╝");
}

void calculate_triangle_bonus(void) {
    double base = 10.0;
    double height = 8.0;
    double side1 = 10.0, side2 = 8.0, side3 = 6.0;

    double area = 0.5 * base * height;
    double perimeter = side1 + side2 + side3;

    ESP_LOGI(TAG, "\n🎯 โบนัส: สามเหลี่ยม");
    ESP_LOGI(TAG, "╔═══════════════════════════════════════╗");
    ESP_LOGI(TAG, "║ ฐาน: %.2f ซม. / สูง: %.2f ซม.", base, height);
    ESP_LOGI(TAG, "║ 📐 พื้นที่: %.2f ตร.ซม.", area);
    ESP_LOGI(TAG, "║ 🔄 ปริเมตร: %.2f ซม.", perimeter);
    ESP_LOGI(TAG, "╚═══════════════════════════════════════╝");
}

void compare_results(void) {
    ESP_LOGI(TAG, "\n🔍 เปรียบเทียบขนาด:");
    ESP_LOGI(TAG, "╔════════════════════════════════════╗");
    ESP_LOGI(TAG, "║ 🏟️ สนามฟุตบอล: ใหญ่ที่สุด (6,000 ตร.ม.)");
    ESP_LOGI(TAG, "║ 🏊‍♀️ สระน้ำกลม: กลาง (78.54 ตร.ม.)");
    ESP_LOGI(TAG, "║ 🎁 กล่อง: เล็กที่สุด (300 ลบ.ซม.)");
    ESP_LOGI(TAG, "╚════════════════════════════════════╝");
}

void show_math_facts(void) {
    ESP_LOGI(TAG, "\n📚 ความรู้ทางคณิตศาสตร์:");
    ESP_LOGI(TAG, "╔═══════════════════════════════════════╗");
    ESP_LOGI(TAG, "║ สี่เหลี่ยม: ย × ก = พื้นที่");
    ESP_LOGI(TAG, "║ วงกลม: π × r² = พื้นที่");
    ESP_LOGI(TAG, "║ กล่อง: ย×ก×ส = ปริมาตร");
    ESP_LOGI(TAG, "║ π ≈ 3.14159 | 1 ไร่ = 1,600 ตร.ม.");
    ESP_LOGI(TAG, "╚═══════════════════════════════════════╝");
}

void app_main(void) {
    ESP_LOGI(TAG, "🚀 เริ่มโปรแกรม ADVANCED MATH\n");

    shape_t football_field = {"สนามฟุตบอล", 100.0, 60.0, 0.0};
    shape_t swimming_pool = {"สระน้ำกลม", 5.0, 0.0, 2.0};
    shape_t gift_box = {"กล่องของขวัญ", 20.0, 15.0, 10.0};

    // 🎨 ASCII Art
    ESP_LOGI(TAG, "   🏟️     🏊‍♀️     🎁");
    ESP_LOGI(TAG, " ┌─────┐  ╭─────╮  ┌─────┐");
    ESP_LOGI(TAG, " │ ⚽  │  │ 💧💧 │  │ 🎀  │");
    ESP_LOGI(TAG, " │     │  │     │  │     │");
    ESP_LOGI(TAG, " └─────┘  ╰─────╯  └─────┘\n");

    calculate_rectangle(football_field);
    vTaskDelay(pdMS_TO_TICKS(1500));

    calculate_circle(swimming_pool);
    vTaskDelay(pdMS_TO_TICKS(1500));

    calculate_box(gift_box);
    vTaskDelay(pdMS_TO_TICKS(1500));

    compare_results();
    vTaskDelay(pdMS_TO_TICKS(1500));

    show_math_facts();
    vTaskDelay(pdMS_TO_TICKS(1500));

    calculate_triangle_bonus();

    ESP_LOGI(TAG, "\n✅ เสร็จสิ้นการคำนวณทั้งหมด!");
    ESP_LOGI(TAG, "🎓 ได้เรียนรู้: struct, #define, ฟังก์ชัน, พื้นที่, ปริมาตร\n");
}