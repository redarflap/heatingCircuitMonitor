#include <string.h>
#include "esp_log.h"
#include <esp_err.h>
#include "driver/uart.h"
#include "mbusService.h"
#include "uartservice.h"

MbusService::MbusService(MbusServiceConfig config, std::shared_ptr<UartService> uartService)
    : config(config), uart(uartService)
{
  ESP_LOGD(TAGMBUS, "Creating service");
}

MbusService::~MbusService()
{
  ESP_LOGD(TAGMBUS, "Destroying instance");
}

void MbusService::init()
{
  ESP_LOGI(TAGMBUS, "Initializing service ...");

  uart->setReceiveHandler([&](std::vector<uint8_t> data)
                          {
                            if (data.empty())
                            {
                              ESP_LOGD(TAGMBUS, "Received data is empty");
                            }
                            else
                            {
                              // Buffer for formatted string
                              char buf[3 * data.size()]; // each byte -> "XX " = 3 chars max
                              char *ptr = buf;

                              for (size_t i = 0; i < data.size(); ++i)
                              {
                                int n = snprintf(ptr, 4, "%02X", data[i]); // 2 hex digits
                                ptr += n;

                                if (i != data.size() - 1)
                                {
                                  *ptr++ = ' '; // add space between bytes
                                }
                              }

                              *ptr = '\0'; // null-terminate string
                              ESP_LOGD(TAGMBUS, "Received data: %s", buf);
                            }

                            if (onReceive != nullptr){
                              ESP_LOGD(TAGMBUS, "Calling onReceive handler");
                              onReceive(data);} });
}

int MbusService::resetBus(uint8_t address)
{
  uint8_t checksum = (0x40 + address) & 0xFF;

  ESP_LOGD(TAGMBUS, "Sending bus reset to %X", address);
  return uart->sendBytes({0x10, 0x40, address, checksum, 0x16});
}

int MbusService::requestData(uint8_t address)
{
  uint8_t checksum = (0x5B + address) & 0xFF;

  ESP_LOGD(TAGMBUS, "Sending data request to %X", address);
  return uart->sendBytes({0x10, 0x5B, address, checksum, 0x16});
}
