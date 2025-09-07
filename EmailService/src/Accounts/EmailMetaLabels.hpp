#pragma once

namespace email_service::accounts {

class EmailMetaLabels{
public:
   static const char* getSeparator() {  return ","; }
   static const char* getTypeKey() {  return "<type>:"; }
   static const char* getContentKey() {  return "<content>:"; }

   static const char* getSuspiciousReportValue() {  return "suspicious-report"; }
   static const char* getSuspiciousBlockValue() {  return "suspicious-block"; }
};

} // namespace email_service::accounts