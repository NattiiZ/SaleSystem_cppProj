#ifndef SELL_H
#define SELL_H

#include "Globals.h"

void Sell(float pricePPU[3][4], int &OrderID, int stock[3][4], int stockDefault[3][4], string product[3][4], int &CustomerID, bool &Update);
void Cart(int amountItem, int OrderID, string cartProduct[24], int cartAmount[24], float cartPrice[24]);

#endif
