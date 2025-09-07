#include "IEmailAddress.hpp"
#include <string>
#include <vector>

namespace email_service::common {

class INetworkSender {
public:
  virtual void send(std::string endpoint,
                    const std::vector<std::byte> &data) = 0;

  virtual ~INetworkSender() = default;
};

} // namespace email_service::common