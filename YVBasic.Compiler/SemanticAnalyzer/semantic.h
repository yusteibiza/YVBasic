#pragma once

#include <vector>
#include "../Parser/node.h"

namespace YV { namespace SemanticAnalyzer {

// SemanticValidator para validar tipos y scope analysis VB6
class SemanticValidator;

// Factory function (declarada en header)
SemanticValidator createSemanticAnalyzer();

} } // namespace YV::SemanticAnalyzer
