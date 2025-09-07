#include "EmailAnalyser.hpp"
#include <algorithm>
#include <string_view>

namespace email_service::messages {

EmailAnalyser::AnalysisResult
EmailAnalyser::analyzeEmail(const IEmailMessage &msg) {

  if (findMalwarePattern(msg.getByteData()))
    return AnalysisResult::Suspicious;

  if (findSpamVocabulary(msg.getContent()))
    return AnalysisResult::Spam;

  return AnalysisResult::Normal;
}

void EmailAnalyser::setMalwarePattern(
    const std::vector<std::byte> &malware_pattern) {
  malware_pattern_ = malware_pattern;
}

bool EmailAnalyser::findMalwarePattern(const std::vector<std::byte> &data) {
  auto findSubsequence = [](const std::vector<std::byte> &sequence,
                            const std::vector<std::byte> &subsequence) {
    auto result = std::search(sequence.begin(), sequence.end(),
                              subsequence.begin(), subsequence.end());
    return result != sequence.end();
  };
  auto xorBytes = [](std::byte byteValue, std::byte xorByte) {
    unsigned char byte = static_cast<unsigned char>(byteValue);
    unsigned char xorValue = static_cast<unsigned char>(xorByte);
    unsigned char result = byte ^ xorValue;
    return std::byte(result);
  };

  if(malware_pattern_.empty())
    return false;

  if (findSubsequence(data, malware_pattern_))
    return true;

  std::vector<std::byte> masked_pattern(malware_mask_.size());
  for (const std::byte maskByte : malware_mask_) {
    std::transform(malware_pattern_.begin(), malware_pattern_.end(),
                   masked_pattern.begin(),
                   [maskByte, xorBytes](std::byte byteValue) {
                     return xorBytes(byteValue, maskByte);
                   });
    if (findSubsequence(data, masked_pattern))
      return true;
  }

  return false;
}

bool EmailAnalyser::findSpamVocabulary(const std::string_view &message) {
  for (const std::string &word : spam_vocabulary_) {
    if(word.empty())
      continue;
    auto result = std::search(message.begin(), message.end(), word.begin(),
                              word.end(), [](char lhs, char rhs) {
                                return std::tolower(lhs) == std::tolower(rhs);
                              });
    if (result != message.end())
      return true;
  }
  return false;
}

} // namespace email_service::messages