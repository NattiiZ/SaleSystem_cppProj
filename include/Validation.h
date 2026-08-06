#ifndef VALIDATION_H
#define VALIDATION_H

#include "Globals.h"

void NoData();
void NotFound(string type);
bool DateFormat_Check(string checkDate);
bool NameFormat_Check(string Name, string type);
bool EmailFormat_Check(string emailCheck);

#endif
