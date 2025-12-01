#include <WiFi.h>
#include <WebServer.h>
#include "esp_camera.h"

// ========================
//  CONFIG WIFI
// ========================
const char* WIFI_SSID = "Galaxy A15";
const char* WIFI_PASS = "30032008";

WebServer server(80);

// ========================
//  PINES PARA AI THINKER
// ========================
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27

#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

// ========================
//  FUNCION: CAPTURAR JPG
// ========================
void sendJpg()
{
  camera_fb_t * fb = esp_camera_fb_get();
  if (!fb) {
    server.send(503, "text/plain", "Camera Capture Failed");
    return;
  }

  server.setContentLength(fb->len);
  server.send(200, "image/jpeg");
  WiFiClient client = server.client();
  client.write(fb->buf, fb->len);

  esp_camera_fb_return(fb);
}

// ========================
//  RESOLUCIÓN ALTA
// ========================
void handleJpgHi()
{
  sensor_t * s = esp_camera_sensor_get();
  s->set_framesize(s, FRAMESIZE_SVGA);  // 800x600 approx
  sendJpg();
}

// ========================
//  RESOLUCIÓN BAJA
// ========================
void handleJpgLo()
{
  sensor_t * s = esp_camera_sensor_get();
  s->set_framesize(s, FRAMESIZE_QVGA);  // 320x240
  sendJpg();
}

// ========================
//  SETUP
// ========================
void setup()
{
  Serial.begin(115200);
  delay(200);

  // ------ CONFIG CAMARA ------
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;

  config.frame_size = FRAMESIZE_SVGA; // arranca en alta
  config.jpeg_quality = 15;           
  config.fb_count = 2;

  if (esp_camera_init(&config) != ESP_OK) {
    Serial.println("Camera init failed");
    return;
  }

  // ------ WIFI ------
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi conectado!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  // ------ SERVIDOR ------
  server.on("/cam-hi.jpg", handleJpgHi);
  server.on("/cam-lo.jpg", handleJpgLo);
  server.begin();

  Serial.println("Listo!");
  Serial.println("Baja resolución:  http://" + WiFi.localIP().toString() + "/cam-lo.jpg");
  Serial.println("Alta resolución:  http://" + WiFi.localIP().toString() + "/cam-hi.jpg");
}

// ========================
// LOOP
// ========================
void loop()
{
  server.handleClient();
}
