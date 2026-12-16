// Link-time stubs for entityValueInitProcessor 0x00907e10 (tools/matching/ltcg.py). The original is built with
// /GL + link /LTCG: processXmlDecl (0x00905990) is reached only inside the /GL set, so the caller passes it
// parser in edx, isGeneralTextEntity in ecx, s in eax and next on the stack (caller-cleaned).
#define XML_UNICODE_WCHAR_T
#include "../../s00908c00/s00908c00.h"

#pragma comment(linker, "/EXPORT:?entityValueInitProcessor@@YA?AW4XML_Error@@PAUXML_ParserStruct@@PBD1PAPBD@Z")

int __cdecl ltcgstub_xmldecl_sink(int, int, int, int);

__declspec(noinline) enum XML_Error
processXmlDecl(XML_Parser parser, int isGeneralTextEntity,
               const char *s, const char *next)
{
  // This argument order makes the back end give the caller the original register assignment.
  int r = ltcgstub_xmldecl_sink((int)s, (int)parser, isGeneralTextEntity, (int)next);
  return (enum XML_Error)r;
}

// The original also calls it with isGeneralTextEntity = 1 (externalEntityInitProcessor3), so the
// argument is not constant-folded away.
__declspec(noinline) enum XML_Error
keep_alive_907e10(XML_Parser parser, const char *s, const char *next)
{
  return processXmlDecl(parser, 1, s, next);
}
