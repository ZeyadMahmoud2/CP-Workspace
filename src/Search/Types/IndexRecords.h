#pragma once
#include "../../Common/Includes.h"

// useful structs -------------------------------------------------------------------------------

struct clsCategoryIndexEntry {int Id;string Name;};
struct clsProblemIndexEntry {int Id;string Topic;string Notes;};
struct clsTemplateMatch {int TemplateIndex;};
struct clsCategorySearchGroup {int CategoryID;bool CategoryNameMatched = false;vector<clsTemplateMatch> Templates;};
struct clsProblemMatch {int ProblemID;};
struct clsDaySearchGroup {string Date;vector<clsProblemMatch> Problems;};
