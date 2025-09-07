#include "IEmailAddress.hpp"
#include <memory>
#include <vector>

namespace email_service::common {

class IContactBook {
public:
  virtual std::string getAdministratorContact() const = 0;

  virtual std::string getSecurityContact() const = 0;

  virtual std::vector<std::string> getUserContacts() const = 0;

  virtual ~IContactBook() = default;
};

} // namespace email_service::common