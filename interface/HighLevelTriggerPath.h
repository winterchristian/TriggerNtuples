#pragma once

#include <regex>
#include <string>
#include <vector>

using namespace std;

/// Represents a High-Level Trigger (HLT) path with its metadata and module information.
/// Provides methods to query trigger path properties, module indices, and save tag information.
class HighLevelTriggerPath {

public:
    /// Default constructor initializing all members to default values.
    HighLevelTriggerPath();

    /// Constructor initializing all members with provided values and parsing name/version info.
    ///
    /// @param fullName Complete trigger path name (e.g., "HLT_DoubleTau_v1")
    /// @param index Index of this trigger path in the trigger menu
    /// @param modules Vector of module names comprising this trigger path
    /// @param modulesSaveTags Vector of modules that save trigger objects
    HighLevelTriggerPath(const string&, const int&, const vector<string>&, const vector<string>&);

    /// Returns the full trigger path name (name + version).
    const string& get_fullName();

    /// Returns the trigger path name without version suffix.
    const string& get_name();

    /// Returns the version string extracted from the full name (e.g., "v1").
    const string& get_version();

    /// Returns the index of this trigger path in the trigger menu.
    const int& get_index();

    /// Returns the vector of module names that comprise this trigger path.
    const vector<string>& get_modules();

    /// Returns the vector of module names that save trigger objects.
    const vector<string>& get_modulesSaveTags();

    /// Checks if a given module is in the modulesSaveTags list.
    ///
    /// @param module Module name to search for
    /// @return true if module is in modulesSaveTags, false otherwise
    const bool isInModulesSaveTags(const string&);

    /// Finds the index of a module in the modules vector.
    ///
    /// @param module Module name to search for
    /// @return Index of the module, or -1 if not found
    const int moduleIndex(const string&);

private:
    /// Splits a full trigger path name into base name and version components.
    ///
    /// @param fullName Full trigger path name to parse
    /// @return Pair of (base_name, version_string)
    /// @throws out_of_range if fullName does not match expected format
    const pair<string, string> splitName(const string&);

    /// Complete trigger path name including version (e.g., "HLT_DoubleTau_v1").
    string fullName;

    /// Trigger path name without version suffix (e.g., "HLT_DoubleTau").
    string name;

    /// Version string extracted from full name (e.g., "v1").
    string version;

    /// Index of this trigger path in the trigger menu.
    int index;

    /// List of module names that comprise this trigger path.
    vector<string> modules;

    /// List of module names that save trigger objects to the event.
    vector<string> modulesSaveTags;

    /// Regular expression pattern for parsing trigger path names (name_version format).
    const regex nameRegex_ = regex("^(\\.+)_(v\\d+)$");
};