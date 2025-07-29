#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "esp_log.h"

static const char *TAG = "VALIDATION_SYSTEM";

// ✅ ตรวจสอบรูปแบบอีเมลแบบพื้นฐาน
bool is_valid_email(const char *email) {
    const char *at = strchr(email, '@');
    const char *dot = strrchr(email, '.');
    return at && dot && at < dot && (dot - at) > 1;
}

// ✅ ตรวจสอบเบอร์โทรศัพท์ (10 หลัก, ขึ้นต้นด้วย 0)
bool is_valid_phone(const char *phone) {
    if (strlen(phone) != 10 || phone[0] != '0') return false;
    for (int i = 0; i < 10; i++) {
        if (!isdigit((unsigned char)phone[i])) return false;
    }
    return true;
}

// ✅ ตรวจสอบเลขบัตรประชาชนไทย (13 หลัก พร้อม check digit)
bool is_valid_id(const char *id) {
    if (strlen(id) != 13) return false;
    for (int i = 0; i < 13; i++) {
        if (!isdigit((unsigned char)id[i])) return false;
    }

    int sum = 0;
    for (int i = 0; i < 12; i++) {
        sum += (id[i] - '0') * (13 - i);
    }
    int check_digit = (11 - (sum % 11)) % 10;
    return check_digit == (id[12] - '0');
}

// 🧪 main loop สำหรับรับค่าจากผู้ใช้และตรวจสอบความถูกต้อง
void app_main(void) {
    char email[100];
    char phone[20];
    char id[20];

    // 🔁 รับค่าอีเมล
    while (1) {
        printf("📧 กรุณาใส่อีเมล: ");
        fgets(email, sizeof(email), stdin);
        email[strcspn(email, "\n")] = '\0';  // ตัด newline

        if (is_valid_email(email)) {
            ESP_LOGI(TAG, "✅ อีเมลถูกต้อง: %s", email);
            break;
        } else {
            ESP_LOGW(TAG, "❌ อีเมลไม่ถูกต้อง ลองใหม่อีกครั้ง");
        }
    }

    // 🔁 รับค่าเบอร์โทรศัพท์
    while (1) {
        printf("📱 กรุณาใส่เบอร์โทรศัพท์ (10 หลัก): ");
        fgets(phone, sizeof(phone), stdin);
        phone[strcspn(phone, "\n")] = '\0';

        if (is_valid_phone(phone)) {
            ESP_LOGI(TAG, "✅ เบอร์โทรถูกต้อง: %s", phone);
            break;
        } else {
            ESP_LOGW(TAG, "❌ เบอร์โทรไม่ถูกต้อง ลองใหม่อีกครั้ง");
        }
    }

    // 🔁 รับค่าเลขบัตรประชาชน
    while (1) {
        printf("🪪 กรุณาใส่เลขบัตรประชาชน (13 หลัก): ");
        fgets(id, sizeof(id), stdin);
        id[strcspn(id, "\n")] = '\0';

        if (is_valid_id(id)) {
            ESP_LOGI(TAG, "✅ เลขบัตรประชาชนถูกต้อง: %s", id);
            break;
        } else {
            ESP_LOGW(TAG, "❌ เลขบัตรไม่ถูกต้อง ลองใหม่อีกครั้ง");
        }
    }

    // 🔚 สรุปผล
    ESP_LOGI(TAG, "🎉 ข้อมูลทั้งหมดผ่านการตรวจสอบเรียบร้อยแล้ว!");
}