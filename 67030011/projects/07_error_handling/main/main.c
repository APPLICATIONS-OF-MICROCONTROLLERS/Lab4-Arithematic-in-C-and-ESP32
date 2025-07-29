#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "esp_log.h"

#define MAX_RETRIES 3
static const char *TAG = "VALIDATION";

// ฟังก์ชันตรวจสอบ Email เบื้องต้น
bool is_valid_email(const char *email) {
    return (strchr(email, '@') && strchr(email, '.'));
}

// ตรวจสอบเบอร์โทรศัพท์ไทย 10 หลัก
bool is_valid_phone(const char *phone) {
    return strlen(phone) == 10 && phone[0] == '0';
}

// ตรวจสอบเลขบัตรประชาชนไทย 13 หลัก
bool is_valid_national_id(const char *id) {
    if (strlen(id) != 13) return false;
    int sum = 0;
    for (int i = 0; i < 12; i++) {
        if (!isdigit((unsigned char)id[i])) return false;
        sum += (id[i] - '0') * (13 - i);
    }
    int check = (11 - (sum % 11)) % 10;
    return check == (id[12] - '0');
}

// แสดงผลลัพธ์การหาร พร้อมตรวจสอบหารด้วย 0
void divide_pizza(int total, int people) {
    if (people == 0) {
        ESP_LOGE(TAG, "❌ ข้อผิดพลาด: ไม่สามารถหารด้วยศูนย์ได้");
        ESP_LOGI(TAG, "💡 แนะนำ: ตรวจสอบจำนวนลูกค้าก่อนแบ่งพิซซ่า");
        return;
    }
    int result = total / people;
    ESP_LOGI(TAG, "✅ ข้อมูลถูกต้อง: คำนวณสำเร็จ");
    ESP_LOGI(TAG, "📊 ผลลัพธ์: %d ÷ %d = %d ชิ้นต่อคน", total, people, result);
}

void retry_input() {
    char email[50], phone[20], id[20];
    int retries = 0;

    while (retries < MAX_RETRIES) {
        printf("\nกรอกอีเมล: ");
        scanf("%s", email);
        printf("กรอกเบอร์โทรศัพท์: ");
        scanf("%s", phone);
        printf("กรอกรหัสประจำตัวประชาชน: ");
        scanf("%s", id);

        if (!is_valid_email(email)) {
            ESP_LOGW(TAG, "❌ Email ไม่ถูกต้อง (ต้องมี @ และ .)");
        } else if (!is_valid_phone(phone)) {
            ESP_LOGW(TAG, "❌ เบอร์โทรศัพท์ไม่ถูกต้อง (ต้องมี 10 หลักขึ้นต้นด้วย 0)");
        } else if (!is_valid_national_id(id)) {
            ESP_LOGW(TAG, "❌ รหัสประชาชนไม่ถูกต้อง (13 หลักพร้อม checksum)");
        } else {
            ESP_LOGI(TAG, "✅ ข้อมูลทั้งหมดถูกต้อง!");
            divide_pizza(12, 4);  // ตัวอย่าง: แบ่งพิซซ่า
            return;
        }

        retries++;
        ESP_LOGI(TAG, "🔁 ลองใหม่อีกครั้ง (%d/%d)", retries, MAX_RETRIES);
    }

    ESP_LOGE(TAG, "🚫 เกินจำนวนครั้งที่กำหนด (%d ครั้ง) ยกเลิกกระบวนการ", MAX_RETRIES);
}

void app_main() {
    retry_input();
}