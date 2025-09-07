#pragma once

#include "IEmailMessage.hpp"

namespace email_service::messages {

class IEmailAnalyser {
public:
  enum class AnalysisResult {
    Normal,
    Spam,
    Suspicious
  };
  
  virtual AnalysisResult analyzeEmail(const IEmailMessage& msg) = 0;

  virtual ~IEmailAnalyser() = default;
};

} // namespace email_service::messages