#include <regex>
#include <string>
#include <vector>

#include "TauAnalysis/TriggerNtuples/interface/HighLevelTriggerPath.h"

using namespace std;

/// Default constructor for HighLevelTriggerPath, initializes all members to default values.
HighLevelTriggerPath::HighLevelTriggerPath() {
  fullName = "";
  name = "";
  version = "";
  index = -1;
  modules = vector<string>();
  modulesSaveTags = vector<string>();
}

/// Constructor for HighLevelTriggerPath, initializes all members to the provided values and splits the full name into name and version.
HighLevelTriggerPath::HighLevelTriggerPath(const string& fullName,
                                           const int& index,
                                           const vector<string>& modules,
                                           const vector<string>& modulesSaveTags)
    : fullName(fullName), index(index), modules(modules), modulesSaveTags(modulesSaveTags) {
  const pair<string, string> nameSplit = splitName(fullName);
  name = nameSplit.first;
  version = nameSplit.second;
}

const string& HighLevelTriggerPath::get_fullName() { return fullName; }

const string& HighLevelTriggerPath::get_name() { return name; }

const string& HighLevelTriggerPath::get_version() { return version; }

const int& HighLevelTriggerPath::get_index() { return index; }

const vector<string>& HighLevelTriggerPath::get_modules() { return modules; }

const vector<string>& HighLevelTriggerPath::get_modulesSaveTags() { return modulesSaveTags; }

const bool HighLevelTriggerPath::isInModulesSaveTags(const string& module) {
  return find(modulesSaveTags.begin(), modulesSaveTags.end(), module) != modulesSaveTags.end();
}

const int HighLevelTriggerPath::moduleIndex(const string& module) {
  for (size_t i = 0; i < modules.size(); ++i) {
    if (module == modules.at(i)) {
      return i;
    }
  }
  return -1;
}

const pair<string, string> HighLevelTriggerPath::splitName(const string& fullName) {
  /// Splits a full trigger path name into base name and version components using regex.
  /// Expected format: "name_vX" where X is a digit (e.g., "HLT_DoubleTau_v1")
  string name = "";
  string version = "";
  smatch nameMatch;
  if (regex_match(fullName, nameMatch, nameRegex_)) {
    if (nameMatch.size() != 3) {
      throw out_of_range("high level trigger path has not the expected format");
    }
    name = nameMatch[1].str();
    version = nameMatch[2].str();
  }
  return pair<string, string>({name, version});
}