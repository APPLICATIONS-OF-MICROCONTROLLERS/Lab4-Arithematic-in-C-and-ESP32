#include <stdio.h>
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "COOKIES_MATH";

void app_main(void)
{
    ESP_LOGI(TAG, "🍪 เริ่มต้นโปรแกรมแบ่งคุกกี้ 🍪");
    ESP_LOGI(TAG, "================================");

    int total_cookies = 24;
    int friends = 6;

    if (friends == 0) {
        ESP_LOGE(TAG, "❌ ข้อผิดพลาด: ไม่สามารถหารด้วยศูนย์ได้!");
        ESP_LOGI(TAG, "   คุกกี้ทั้งหมด %d ชิ้น จะเหลือไว้ทั้งหมด", total_cookies);
        ESP_LOGI(TAG, "🎉 จบโปรแกรม!");
        return;
    }

    int cookies_per_person = total_cookies / friends;
    int remaining_cookies = total_cookies % friends;

    if (remaining_cookies == 0) {
        ESP_LOGI(TAG, "✅ หารลงตัว! ทุกคนได้เท่ากัน");
    } else {
        ESP_LOGI(TAG, "⚠️ หารไม่ลงตัว! เหลือ %d ชิ้น", remaining_cookies);
    }

    ESP_LOGI(TAG, "📖 โจทย์:");
    ESP_LOGI(TAG, "   มีคุกกี้: %d ชิ้น", total_cookies);
    ESP_LOGI(TAG, "   จะแบ่งให้เพื่อน: %d คน", friends);
    ESP_LOGI(TAG, "   ❓ แต่ละคนได้คุกกี้กี่ชิ้น?");
    vTaskDelay(3000 / portTICK_PERIOD_MS);

    ESP_LOGI(TAG, "🧮 ขั้นตอนการคิด:");
    ESP_LOGI(TAG, "   %d ÷ %d = %d ชิ้นต่อคน", total_cookies, friends, cookies_per_person);
    if (remaining_cookies > 0) {
        ESP_LOGI(TAG, "   เศษที่เหลือ = %d ชิ้น", remaining_cookies);
    }

    ESP_LOGI(TAG, "✅ คำตอบ:");
    ESP_LOGI(TAG, "   แต่ละคนได้คุกกี้ %d ชิ้น", cookies_per_person);
    if (remaining_cookies > 0) {
        ESP_LOGI(TAG, "   เหลืออีก %d ชิ้น", remaining_cookies);
    }

    ESP_LOGI(TAG, "🎨 ภาพประกอบการแบ่ง:");
    for (int i = 0; i < total_cookies; i++) {
        printf("🍪");
        if ((i + 1) % cookies_per_person == 0 && i < cookies_per_person * friends)
            printf(" ");  // เว้นวรรคแบ่งคน
    }
    printf("\n");

    for (int person = 1; person <= friends; person++) {
        ESP_LOGI(TAG, "   เพื่อนคนที่ %d: 🍪 x %d", person, cookies_per_person);
    }

    if (remaining_cookies > 0) {
        ESP_LOGI(TAG, "   คุกกี้ที่เหลือ: 🍪 x %d", remaining_cookies);
    }

    // ตัวอย่างเพิ่มเติม
    int ex1 = 15, ex1_friends = 3;
    ESP_LOGI(TAG, "💡 ตัวอย่าง 1: %d ชิ้น ÷ %d คน = %d เหลือ %d",
             ex1, ex1_friends, ex1 / ex1_friends, ex1 % ex1_friends);

    int ex2 = 13, ex2_friends = 4;
    ESP_LOGI(TAG, "💡 ตัวอย่าง 2: %d ชิ้น ÷ %d คน = %d เหลือ %d",
             ex2, ex2_friends, ex2 / ex2_friends, ex2 % ex2_friends);

    // ความสัมพันธ์กับการคูณ
    ESP_LOGI(TAG, "🔄 ความสัมพันธ์กับการคูณ:");
    ESP_LOGI(TAG, "   %d ÷ %d = %d", total_cookies, friends, cookies_per_person);
    ESP_LOGI(TAG, "   %d × %d = %d", cookies_per_person, friends, cookies_per_person * friends);
    if (remaining_cookies > 0) {
        ESP_LOGI(TAG, "   ผลรวม: %d + %d = %d", cookies_per_person * friends, remaining_cookies, total_cookies);
    }

    // ตรวจการหารลงตัวของ 30 คุกกี้
    int cookies = 30;
    ESP_LOGI(TAG, "🔍 คุกกี้ %d ชิ้น หารลงตัวกับ:", cookies);
    for (int i = 1; i <= 10; i++) {
        if (cookies % i == 0) {
            ESP_LOGI(TAG, "   ✅ %d คน → คนละ %d ชิ้น", i, cookies / i);
        }
    }

    // สรุป
    ESP_LOGI(TAG, "📚 สิ่งที่เรียนรู้:");
    ESP_LOGI(TAG, "   - การหารเลขและหาเศษ");
    ESP_LOGI(TAG, "   - การจัดกลุ่มและกระจายของแบบเท่าๆ กัน");
    ESP_LOGI(TAG, "   - การตรวจสอบการหารด้วยศูนย์");
    ESP_LOGI(TAG, "   - ความสัมพันธ์ระหว่างคูณและหาร");

    ESP_LOGI(TAG, "🎉 จบโปรแกรมแบ่งคุกกี้!");
    ESP_LOGI(TAG, "📖 อ่านต่อในโปรเจคถัดไป: 05_mixed_shopping");

    vTaskDelay(3000 / portTICK_PERIOD_MS);
}