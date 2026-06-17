#pragma once

#define LGFX_USE_V1
#include <LovyanGFX.hpp>

#include "config.h"

/** LovyanGFX device: GC9A01 on SPI. Pin values come from config.h.
 *
 *  ESP32-C3 / C3-Zero fixes:
 *  - dma_channel = SPI_DMA_CH_AUTO  (required for reliable DMA on C3)
 *  - use_lock    = false            (prevents SPI mutex deadlock on warm reboot)
 *  - readable    = false            (write-only panel; silences MISO warning)
 */
class LGFX : public lgfx::LGFX_Device {
  lgfx::Bus_SPI _bus;
  lgfx::Panel_GC9A01 _panel;

public:
  LGFX() {
    {
      auto cfg = _bus.config();
      cfg.spi_host    = SPI2_HOST;
      cfg.dma_channel = SPI_DMA_CH_AUTO;
      cfg.freq_write  = config::kDisplaySpiWriteHz;
      cfg.pin_sclk    = static_cast<int>(config::kDisplayPinSclk);
      cfg.pin_mosi    = static_cast<int>(config::kDisplayPinMosi);
      cfg.pin_miso    = -1;
      cfg.pin_dc      = static_cast<int>(config::kDisplayPinDc);
      cfg.use_lock    = false;
      _bus.config