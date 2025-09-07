#include "EmailMessage.hpp"
#include <string>

namespace email_service::messages {

std::vector<std::byte>
EmailMessage::concatenateToBinary(std::string_view recepient,
                                  std::string_view metadata,
                                  std::string_view content) {

  // TODO pack better it's too dumb
  std::string packed_message = std::string(recepient) + std::string("\n") +
                               std::string(metadata) + std::string("\n") +
                               std::string(content);

  std::vector<std::byte> binary_data;
  binary_data.resize(packed_message.size());
  for (int i = 0; i < packed_message.size(); ++i)
    binary_data[i] = std::byte{static_cast<unsigned char>(packed_message[i])};

  return binary_data;
}

std::array<std::string_view, 3> EmailMessage::remapViewsOnData(
    std::string_view recepient, std::string_view metadata,
    std::string_view content, const std::vector<std::byte> &data) {
  std::array<std::string_view, 3> remapped_views;

  remapped_views[0] = std::string_view(
      reinterpret_cast<const char *>(data.data()), recepient.size());

  size_t offset_metadata = recepient.size() + 1;
  remapped_views[1] = std::string_view(
      reinterpret_cast<const char *>(data.data()) + offset_metadata,
      metadata.size());

  size_t offset_content = recepient.size() + 1 + metadata.size() + 1;
  remapped_views[2] = std::string_view(
      reinterpret_cast<const char *>(data.data()) + offset_content,
      content.size());

  return remapped_views;
}

EmailMessage::EmailMessage(std::string_view recepient, std::string_view content,
                           std::string_view metadata)
    : data_(concatenateToBinary(recepient, metadata, content)),
      views_(remapViewsOnData(recepient, metadata, content, data_)) {}

std::string_view EmailMessage::getRecepient() const { return views_.front(); }

std::string_view EmailMessage::getMetadata() const { return views_[1]; }

std::string_view EmailMessage::getContent() const { return views_.back(); }

const std::vector<std::byte> &EmailMessage::getByteData() const {
  return data_;
}

} // namespace email_service::messages