#include <stdio.h>
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "TOYS_MATH";

void app_main(void)
{
    ESP_LOGI(TAG, "🧸 เริ่มต้นโปรแกรมนับของเล่นของน้อง 🧸");
    ESP_LOGI(TAG, "=========================================");

    // 🧮 ตัวแปรเริ่มต้น
    int toys_have = 15;         // จำนวนของเล่นทั้งหมด
    int toys_give_away = 7;     // จำนวนที่แจกไป
    int dolls = 5;              // จำนวนตุ๊กตา
    int robots = 2;             // จำนวนหุ่นยนต์
    int toys_remaining = toys_have - toys_give_away;
    int total_toys = toys_have + dolls + robots;

    // 🧠 โจทย์ใหม่: แจกของเล่นให้เพื่อน 10 คน คนละ 2 ชิ้น
    int friends = 10;
    int toys_per_friend = 2;
    int required_toys = friends * toys_per_friend;

    ESP_LOGI(TAG, "🎁 โจทย์การแจกของเล่นให้เพื่อน:");
    ESP_LOGI(TAG, "   น้องมีของเล่น: %d ชิ้น", toys_have);
    ESP_LOGI(TAG, "   อยากแจกให้เพื่อน %d คน คนละ %d ชิ้น", friends, toys_per_friend);
    ESP_LOGI(TAG, "   รวมต้องมีของเล่นทั้งหมด: %d ชิ้น", required_toys);

    if (toys_have >= required_toys) {
        ESP_LOGI(TAG, "✅ น้องมีของเล่นพอที่จะแจกให้เพื่อนทุกคน!");
    } else {
        int shortage = required_toys - toys_have;
        ESP_LOGI(TAG, "❌ ของเล่นไม่พอ! ขาดไป %d ชิ้น", shortage);
    }

    // ✅ ตรวจสอบความพอในการแจกของเล่น
    if (toys_have >= toys_give_away) {
        ESP_LOGI(TAG, "✅ ของเล่นพอแจกให้เพื่อนที่เลือกไว้ (%d ชิ้น)", toys_give_away);
    } else {
        ESP_LOGI(TAG, "❌ ของเล่นไม่พอแจก! ต้องการ %d แต่มีแค่ %d ชิ้น",
                 toys_give_away, toys_have);
        toys_give_away = toys_have; // แจกได้เท่าที่มี
        toys_remaining = 0;
    }

    // 🧮 แสดงขั้นตอนการคิด
    ESP_LOGI(TAG, "📖 โจทย์:");
    ESP_LOGI(TAG, "   น้องมีของเล่นทั้งหมด: %d ชิ้น", toys_have);
    ESP_LOGI(TAG, "   แจกไป: %d ชิ้น", toys_give_away);
    ESP_LOGI(TAG, "   เหลืออยู่: %d ชิ้น", toys_remaining);

    ESP_LOGI(TAG, "🪆 ตุ๊กตา: %d ตัว", dolls);
    ESP_LOGI(TAG, "🤖 หุ่นยนต์: %d ตัว", robots);
    ESP_LOGI(TAG, "🎯 รวมของเล่นทั้งหมด (รวมตุ๊กตา + หุ่นยนต์): %d ชิ้น", total_toys);

    ESP_LOGI(TAG, "🎨 ภาพประกอบ:");
    ESP_LOGI(TAG, "   ของเล่นเดิม: 🧸🚗🎲🧩🎮🧸🚁🎯 (%d ชิ้น)", toys_have);
    ESP_LOGI(TAG, "   แจกให้เพื่อน: 🧸🚗🎲 (%d ชิ้น)", toys_give_away);
    ESP_LOGI(TAG, "   เหลืออยู่: 🧩🎮🧸🚁🎯 (%d ชิ้น)", toys_remaining);

    // 📚 สิ่งที่เรียนรู้
    ESP_LOGI(TAG, "📚 สิ่งที่เรียนรู้:");
    ESP_LOGI(TAG, "   1. การลบเลขแบบพื้นฐาน (Subtraction)");
    ESP_LOGI(TAG, "   2. การคูณเพื่อหาค่ารวม (Multiplication)");
    ESP_LOGI(TAG, "   3. การตรวจสอบเงื่อนไข (if statement)");
    ESP_LOGI(TAG, "   4. การจัดการกรณีพิเศษ เช่นของไม่พอแจก");
    ESP_LOGI(TAG, "   5. การนำโจทย์ชีวิตจริงมาคิดในโปรแกรม");

    ESP_LOGI(TAG, "🎉 จบโปรแกรมนับของเล่นของน้องแล้วจ้า!");
    ESP_LOGI(TAG, "📖 อ่านต่อในโปรเจคถัดไป: 03_multiplication_candies");

    vTaskDelay(5000 / portTICK_PERIOD_MS); // รอให้ log แสดงครบก่อนจบ
}