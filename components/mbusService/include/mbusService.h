#pragma once
#include "mbusService.h"
#include "uartService.h"
#include <string>
#include <memory>
#include <functional>

static constexpr const char *TAGMBUS = "MBUS";

typedef struct
{
} MbusServiceConfig;

class MbusService
{
private:
  MbusServiceConfig config;
  std::shared_ptr<UartService> uart;

  using OnReceiveHandler = std::function<void(std::vector<uint8_t> data)>;
  OnReceiveHandler onReceive;

public:
  MbusService(MbusServiceConfig config, std::shared_ptr<UartService> uartService);
  ~MbusService();

  void init();

  void setReceiveHandler(const OnReceiveHandler &handler)
  {
    onReceive = handler;
  }

  int resetBus(uint8_t address = 0xFE);
  int requestData(uint8_t address = 0xFE);
};
