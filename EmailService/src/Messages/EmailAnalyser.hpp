#pragma once

#include "IEmailAnalyser.hpp"
#include <string>
#include <string_view>
#include <vector>

namespace email_service::messages {

class EmailAnalyser : public IEmailAnalyser {
public:
  EmailAnalyser(const std::vector<std::byte> &malware_pattern = {})
      : malware_pattern_(malware_pattern) {}

  virtual AnalysisResult analyzeEmail(const IEmailMessage &msg) override;

  void setMalwarePattern(const std::vector<std::byte> &malware_pattern);

protected:
  bool findMalwarePattern(const std::vector<std::byte> &data);

  bool findSpamVocabulary(const std::string_view &message);

  std::vector<std::byte> malware_pattern_;

  const std::vector<std::byte> malware_mask_{std::byte{0x42}, std::byte{0xE1}};

  const std::vector<std::string> spam_vocabulary_{"discount", "inheritance",
                                                  "lottery"};
};

} // namespace email_service::messages