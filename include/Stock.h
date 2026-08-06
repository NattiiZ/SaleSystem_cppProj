#ifndef STOCK_H
#define STOCK_H

#include "Globals.h"

void CheckStock(int stockDefault[3][4], int stock[3][4], string product[3][4], float pricePPU[3][4]);
void UpdateID(int &OrderID, int &CustomerID);
void Stock(float pricePPU[3][4], int stock[3][4], string product[3][4]);

#endif
