

#pragma once
#include <Arduino.h>
#include <LovyanGFX.hpp>

// ---------- Configuration LovyanGFX : ESP32-C6-LCD-1.9 ----------
class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 _panel;
  lgfx::Bus_SPI      _bus;
  lgfx::Light_PWM    _light;

public:
  LGFX() {
    { // Bus SPI
      auto cfg = _bus.config();
      cfg.spi_host    = SPI2_HOST;
      cfg.spi_mode    = 0;
      cfg.freq_write  = 40000000;
      cfg.freq_read   = 16000000;
      cfg.spi_3wire   = true;
      cfg.use_lock    = true;
      cfg.dma_channel = SPI_DMA_CH_AUTO;
      cfg.pin_sclk    = 5;
      cfg.pin_mosi    = 4;
      cfg.pin_miso    = -1;
      cfg.pin_dc      = 6;
      _bus.config(cfg);
      _panel.setBus(&_bus);
    }
    { // Panneau
      auto cfg = _panel.config();
      cfg.pin_cs           = 7;
      cfg.pin_rst          = 14;
      cfg.pin_busy         = -1;
      cfg.panel_width      = 170;
      cfg.panel_height     = 320;
      cfg.memory_width     = 240;
      cfg.memory_height    = 320;
      cfg.offset_x         = 35;
      cfg.offset_y         = 0;
      cfg.offset_rotation  = 0;
      cfg.readable         = false;
      cfg.invert           = true;    // inversion des couleurs de l'image
      cfg.rgb_order        = false;
      cfg.dlen_16bit       = false;
      cfg.bus_shared       = false;
      _panel.config(cfg);
    }
    { // Rétroéclairage (GPIO 15, logique inversée)
      auto cfg = _light.config();
      cfg.pin_bl      = 15;
      cfg.invert      = true;         // logique inversée du rétroéclairage
      cfg.freq        = 12000;
      cfg.pwm_channel = 0;
      _light.config(cfg);
      _panel.setLight(&_light);
    }
    setPanel(&_panel);
  }
};

LGFX lcd;

// Initialisation de l'écran (paysage 320x170, rotation 3)
inline void ecranInit() {
            lcd.init();
            lcd.setRotation(3);
            lcd.setColorDepth(16);
            lcd.fillScreen(TFT_BLACK);
}

// Luminosité de 0 (éteint) à 255 (maximum)
inline void ecranLuminosite(uint8_t niveau) {
            lcd.setBrightness(niveau);
}


//
