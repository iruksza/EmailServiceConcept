#pragma once

#include "IEmailMessage.hpp"
#include <array>
#include <vector>

namespace email_service::messages {

class EmailMessage : public IEmailMessage {
public:
  EmailMessage(std::string_view recepient, std::string_view content,
               std::string_view metadata = "");

  EmailMessage(const EmailMessage &) = delete;

  EmailMessage(EmailMessage &&) = delete;

  EmailMessage &operator=(const EmailMessage &) = delete;

  virtual std::string_view getRecepient() const override;

  virtual std::string_view getMetadata() const override;

  virtual std::string_view getContent() const override;

  virtual const std::vector<std::byte> &getByteData() const override;

protected:
  static std::vector<std::byte> concatenateToBinary(std::string_view recepient,
                                                    std::string_view metadata,
                                                    std::string_view content);

  static std::array<std::string_view, 3>
  remapViewsOnData(std::string_view recepient, std::string_view metadata,
                   std::string_view content,
                   const std::vector<std::byte> &data);

  const std::vector<std::byte> data_;

  const std::array<std::string_view, 3> views_;
};

} // namespace email_service::messages