#include <stdio.h>
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "CANDIES_MATH";

void app_main(void)
{
    ESP_LOGI(TAG, "🍬 เริ่มต้นโปรแกรมนับลูกอมในถุง 🍬");
    ESP_LOGI(TAG, "====================================");

    int candies_per_bag = 8;
    int strawberry_bags = 3;
    int orange_bags = 2;
    int grape_bags = 4;

    int total_bags = strawberry_bags + orange_bags + grape_bags;
    int total_candies = total_bags * candies_per_bag;

    ESP_LOGI(TAG, "🍓 สตรอเบอร์รี่: %d ถุง = %d เม็ด",
             strawberry_bags, strawberry_bags * candies_per_bag);
    ESP_LOGI(TAG, "🍊 รสส้ม: %d ถุง = %d เม็ด",
             orange_bags, orange_bags * candies_per_bag);
    ESP_LOGI(TAG, "🍇 รสองุ่น: %d ถุง = %d เม็ด",
             grape_bags, grape_bags * candies_per_bag);

    ESP_LOGI(TAG, "📖 โจทย์:");
    ESP_LOGI(TAG, "   มีถุงลูกอม: %d ถุง", total_bags);
    ESP_LOGI(TAG, "   ถุงละ: %d เม็ด", candies_per_bag);
    ESP_LOGI(TAG, "   ❓ มีลูกอมทั้งหมดกี่เม็ด?");
    ESP_LOGI(TAG, "");

    vTaskDelay(3000 / portTICK_PERIOD_MS);

    ESP_LOGI(TAG, "🧮 ขั้นตอนการคิด:");
    ESP_LOGI(TAG, "   %d × %d = %d เม็ด", total_bags, candies_per_bag, total_candies);

    ESP_LOGI(TAG, "✅ คำตอบ:");
    ESP_LOGI(TAG, "   มีลูกอมทั้งหมด %d เม็ด", total_candies);

    ESP_LOGI(TAG, "🎨 ภาพประกอบ:");
    for (int i = 1; i <= total_bags; i++) {
        ESP_LOGI(TAG, "   ถุงที่ %d: 🍬🍬🍬🍬🍬🍬🍬🍬 (%d เม็ด)", i, candies_per_bag);
    }
    ESP_LOGI(TAG, "   รวมทั้งหมด: %d เม็ด", total_candies);

    // เปรียบเทียบกับการบวกซ้ำๆ
    ESP_LOGI(TAG, "🔄 เปรียบเทียบกับการบวกซ้ำๆ:");
    ESP_LOGI(TAG, "   การคูณ: %d × %d = %d", total_bags, candies_per_bag, total_candies);

    int sum_check = 0;
    ESP_LOGI(TAG, "   การบวกซ้ำๆ:");
    for (int i = 1; i <= total_bags; i++) {
        sum_check += candies_per_bag;
        if (i == total_bags) {
            ESP_LOGI(TAG, "     + %d = %d", candies_per_bag, sum_check);
        } else {
            ESP_LOGI(TAG, "     + %d", candies_per_bag);
        }
    }

    // ตารางสูตรคูณ
    ESP_LOGI(TAG, "📊 ตารางสูตรคูณของ %d:", candies_per_bag);
    for (int i = 1; i <= 10; i++) {
        ESP_LOGI(TAG, "   %d × %d = %d", i, candies_per_bag, i * candies_per_bag);
        vTaskDelay(300 / portTICK_PERIOD_MS);
    }

    // ตัวอย่างเพิ่มเติม
    ESP_LOGI(TAG, "💡 ตัวอย่างเพิ่มเติม:");
    ESP_LOGI(TAG, "   ถ้ามี 3 ถุง: 3 × 8 = %d", 3 * 8);
    ESP_LOGI(TAG, "   ถ้ามี 7 ถุง: 7 × 4 = %d", 7 * 4);

    // แนวคิดขั้นสูง
    ESP_LOGI(TAG, "🎓 แนวคิดขั้นสูง:");
    ESP_LOGI(TAG, "   สับเปลี่ยน: %d × %d = %d × %d = %d",
             total_bags, candies_per_bag, candies_per_bag, total_bags, total_candies);
    ESP_LOGI(TAG, "   คูณด้วย 0: %d × 0 = 0", total_bags);
    ESP_LOGI(TAG, "   คูณด้วย 1: %d × 1 = %d", candies_per_bag, candies_per_bag);

    // แจกให้เพื่อน
    int friends = 12;
    int candies_per_friend = total_candies / friends;
    int remaining_candies = total_candies % friends;
    ESP_LOGI(TAG, "👥 แจกให้เพื่อน %d คน:", friends);
    ESP_LOGI(TAG, "   คนละ %d เม็ด", candies_per_friend);
    ESP_LOGI(TAG, "   เหลืออีก %d เม็ด", remaining_candies);

    // สรุปการเรียนรู้
    ESP_LOGI(TAG, "📚 สรุปสิ่งที่เรียนรู้:");
    ESP_LOGI(TAG, "   - การคูณคือการบวกซ้ำ ๆ");
    ESP_LOGI(TAG, "   - ใช้ for loop แสดงผลซ้ำได้");
    ESP_LOGI(TAG, "   - คุณสมบัติของการคูณ เช่นสับเปลี่ยน คูณศูนย์ คูณหนึ่ง");
    ESP_LOGI(TAG, "   - การแจกแล้วหารเท่ากันด้วยเศษเหลือ");

    ESP_LOGI(TAG, "🎉 จบโปรแกรมนับลูกอมในถุง!");
    ESP_LOGI(TAG, "📖 อ่านต่อในโปรเจคถัดไป: 04_division_cookies");

    vTaskDelay(3000 / portTICK_PERIOD_MS); // รอให้แสดงผลครบก่อนจบ
}