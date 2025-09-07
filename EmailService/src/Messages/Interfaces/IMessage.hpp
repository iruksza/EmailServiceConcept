#pragma once

namespace email_service::messages {

class IMessage {
public:
  virtual ~IMessage() = default;
};

}; // namespace email_service::messages