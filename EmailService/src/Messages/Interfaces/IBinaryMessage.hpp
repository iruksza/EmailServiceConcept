#pragma once

#include "IMessage.hpp"
#include <vector>

namespace email_service::messages {

class IBinaryMessage : public IMessage {
public:
  virtual const std::vector<std::byte>& getByteData() const = 0;

  virtual ~IBinaryMessage() = default;
};

}; // namespace email_service::messages