#include <stdio.h>
#include <string.h>
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "SHOPPING_MATH";

// โครงสร้างข้อมูลสินค้า
typedef struct {
    char name[20];
    int quantity;
    float price_per_unit;
    float total_price;
} product_t;

void calculate_product_total(product_t *product) {
    product->total_price = product->quantity * product->price_per_unit;
}

void display_product(const product_t *product) {
    ESP_LOGI(TAG, "   %s: %d × %.0f = %.0f บาท",
             product->name, product->quantity, product->price_per_unit, product->total_price);
}

float calculate_total_bill(product_t products[], int count) {
    float total = 0.0;
    for (int i = 0; i < count; i++) {
        calculate_product_total(&products[i]);
        total += products[i].total_price;
    }
    return total;
}

float apply_percent_discount(float total, float percent) {
    return total * (percent / 100.0);
}

float calculate_vat(float amount, float vat_rate) {
    return amount * vat_rate;
}

float split_payment(float amount, int people) {
    if (people <= 0) {
        ESP_LOGE(TAG, "Error: จำนวนคนต้องมากกว่า 0");
        return 0.0;
    }
    return amount / people;
}

void app_main(void)
{
    ESP_LOGI(TAG, "🛒 เริ่มต้นโปรแกรมซื้อของที่ตลาด 🛒");
    ESP_LOGI(TAG, "=====================================");

    product_t products[] = {
        {"ทุเรียน", 6, 15.0, 0.0},
        {"กล้วย", 12, 8.0, 0.0},
        {"เงาะ", 8, 12.0, 0.0},
        {"น้ำอ้อย", 2, 5.0, 0.0} // ✨ สินค้าที่ชื่นชอบ
    };
    int product_count = sizeof(products) / sizeof(products[0]);

    float discount_percent = 10.0;   // ส่วนลดแบบเปอร์เซ็นต์
    float vat_rate = 0.07;           // VAT 7%
    int people = 3;                  // จำนวนคนแบ่งจ่าย

    float subtotal = calculate_total_bill(products, product_count);
    float discount = apply_percent_discount(subtotal, discount_percent);
    float discounted_total = subtotal - discount;
    float vat = calculate_vat(discounted_total, vat_rate);
    float final_total = discounted_total + vat;
    float per_person = split_payment(final_total, people);

    // แสดงใบเสร็จ
    ESP_LOGI(TAG, "🧾 ใบเสร็จรับเงิน:");
    ESP_LOGI(TAG, "   ==========================================");
    ESP_LOGI(TAG, "   🏪 ตลาดสดใหม่ 🏪");
    ESP_LOGI(TAG, "   ==========================================");
    for (int i = 0; i < product_count; i++) {
        display_product(&products[i]);
    }
    ESP_LOGI(TAG, "   ----------------------------------------");
    ESP_LOGI(TAG, "   ยอดรวมก่อนส่วนลด:         %.0f บาท", subtotal);
    ESP_LOGI(TAG, "   ส่วนลด %.0f%%:              -%.2f บาท", discount_percent, discount);
    ESP_LOGI(TAG, "   ยอดหลังส่วนลด:            %.2f บาท", discounted_total);
    ESP_LOGI(TAG, "   VAT 7%%:                   +%.2f บาท", vat);
    ESP_LOGI(TAG, "   ========================================");
    ESP_LOGI(TAG, "   ยอดสุทธิ:                  %.2f บาท", final_total);
    ESP_LOGI(TAG, "   แบ่งจ่าย %d คน:             %.2f บาท/คน", people, per_person);
    ESP_LOGI(TAG, "   ========================================");
    ESP_LOGI(TAG, "   ขอบคุณที่ใช้บริการ 😊");

    vTaskDelay(2000 / portTICK_PERIOD_MS);
}