#include <WiFi.h>
#include <HTTPClient.h>

// Giả lập cảm biến DHT22 bằng dữ liệu ngẫu nhiên
// Không cần thư viện DHT thật

const char* ssid = "Wokwi-GUEST";       // WiFi ảo của Wokwi
const char* password = "";              // Không có mật khẩu
String apiKey = "4FTWGR2IZDTWO7X1";     // Thay bằng API Key của bạn
const char* server = "https://api.thingspeak.com/update";

void setup() {
  Serial.begin(115200);

  // Kết nối WiFi
  WiFi.begin(ssid, password);
  Serial.print("🔌 Đang kết nối WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n✅ Kết nối WiFi thành công!");
}

void loop() {
  // Tạo dữ liệu nhiệt độ & độ ẩm ngẫu nhiên (mô phỏng môi trường)
  float t = random(200, 350) / 10.0;  // Nhiệt độ 20.0 - 35.0 °C
  float h = random(400, 800) / 10.0;  // Độ ẩm 40.0 - 80.0 %

  Serial.printf("🌡 Nhiệt độ: %.2f°C | 💧 Độ ẩm: %.2f%%\n", t, h);

  // Gửi dữ liệu lên ThingSpeak
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = String(server) + "?api_key=" + apiKey + "&field1=" + String(t) + "&field2=" + String(h);
    http.begin(url);
    int httpCode = http.GET();
    if (httpCode == 200) {
      Serial.println("✅ Gửi dữ liệu thành công!");
    } else {
      Serial.printf("❌ Lỗi gửi dữ liệu! Mã lỗi: %d\n", httpCode);
    }
    http.end();
  } else {
    Serial.println("⚠️ Mất kết nối WiFi!");
  }

  delay(15000); // Gửi dữ liệu mỗi 15 giây (tuân theo giới hạn ThingSpeak)
}
