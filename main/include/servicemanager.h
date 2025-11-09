#pragma once

#include <memory>
#include "uartService.h"
#include "loraService.h"
#include "onewireService.h"
#include "mbusService.h"

static constexpr const char *TAGSVM = "SVM";

class ServiceManager
{
public:
  void setupServices(esp_sleep_wakeup_cause_t wakeupCause)
  {

    uart = std::make_shared<UartService>(UartServiceConfig{
        .uartPort = UART_NUM_1,
        .gpioTx = GPIO_NUM_16,
        .gpioRx = GPIO_NUM_17,
        .uartConfig = uart_config_t{
            .baud_rate = 2400,
            .data_bits = UART_DATA_8_BITS,
            .parity = UART_PARITY_EVEN,
            .stop_bits = UART_STOP_BITS_1,
            .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
            .rx_flow_ctrl_thresh = 0,
        }}

    );

    mbus = std::make_shared<MbusService>(
        MbusServiceConfig{},
        uart);

    lora = std::make_shared<LoraService>(
        LoraServiceConfig{
            .spiHost = SPI2_HOST,
            .gpioMISO = GPIO_NUM_18,
            .gpioMOSI = GPIO_NUM_19,
            .gpioSCL = GPIO_NUM_20,
            .gpioCS = GPIO_NUM_21,
            .gpioRST = GPIO_NUM_22,
            .loraFrequency = static_cast<long>(868e6),
            .crc = true,
            .codingRate = 5,
            .bandwith = 7,
            .spreadingFactor = 7,
        });

    std::vector<gpio_num_t> onewireGpio = {GPIO_NUM_8, GPIO_NUM_10 /*, GPIO_NUM_11*/};
    onewire = std::make_shared<OneWireService>(onewireGpio);
  }

  void initServices(esp_sleep_wakeup_cause_t wakeupCause)
  {
    if (uart.get())
      uart->init();
    if (mbus.get())
      mbus->init();
    if (lora.get())
      lora->init();
    if (onewire.get())
      onewire->init();
  }

  static ServiceManager &getInstance()
  {
    static ServiceManager instance;
    return instance;
  }

  std::shared_ptr<UartService> getUart() { return uart; }
  std::shared_ptr<MbusService> getMbus() { return mbus; }
  std::shared_ptr<LoraService> getLora() { return lora; }
  std::shared_ptr<OneWireService> getOneWire() { return onewire; }

private:
  ServiceManager() = default; // Private constructor
  ~ServiceManager() = default;

  ServiceManager(const ServiceManager &) = delete;
  ServiceManager &operator=(const ServiceManager &) = delete;

  std::shared_ptr<UartService> uart;
  std::shared_ptr<MbusService> mbus;
  std::shared_ptr<LoraService> lora;
  std::shared_ptr<OneWireService> onewire;
};
