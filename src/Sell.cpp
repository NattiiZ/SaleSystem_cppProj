#include "Sell.h"
#include "Stock.h"        // ใช้ CheckStock
#include "Validation.h"   // ใช้ DateFormat_Check, NameFormat_Check, EmailFormat_Check

//#############################################################################
//                              SELL PRODUCT                                  ระบบขายสินค้า
//#############################################################################


void Sell(float pricePPU[3][4], int &OrderID, int stock[3][4], int stockDefault[3][4], string product[3][4], int &CustomerID, bool &Update)
{
    bool confirm=false, success=false;
    char category;
    int amount, item, categoryID, amountItem=0;
    string firstname, lastname, checkDate, emailCheck;
    int cartAmount[24];
    float cartPrice[24];
    string cartProduct[24]; 
    string name, email, date, ID;


    CheckStock(stockDefault, stock, product, pricePPU);     // จะเช็คสต็อคทุกครั้งเพื่อป้องกัน Error และ สินค้าไม่เพียงพอ

    bool FormatCheck;
    do          // ป้อนชื่อจริง และเช็ครูปแบบว่าถูกต้องมั้ย
    {
        system("cls");
        cout << "==== Customer Info ====\n\n";
        cout << "Firstname : ";
        cin >> firstname;
        BlockInput(TRUE);
        FormatCheck = NameFormat_Check(firstname, "firstname");
        BlockInput(FALSE);
    } while (!FormatCheck);
    do          // ป้อนนามสกุล และเช็ครูปแบบว่าถูกต้องมั้ย
    {
        system("cls");
        cout << "==== Customer Info ====\n\n";
        cout << "Firstname : " << firstname << endl;
        cout << "Lastname : ";
        cin >> lastname;
        BlockInput(TRUE);
        FormatCheck = NameFormat_Check(lastname, "lastname");
        BlockInput(FALSE);
    } while (!FormatCheck);
    name = firstname+" "+lastname;

    do          // ป้อนอีเมล และเช็ครูปแบบว่าถูกต้องมั้ย
    {
        system("cls");
        cout << "==== Customer Info ====\n\n";
        cout << "Firstname : " << firstname << endl;
        cout << "Lastname : " << lastname << endl;
        cout << "Email : ";
        cin >> emailCheck;
        BlockInput(TRUE);
        FormatCheck = EmailFormat_Check(emailCheck);
    } while (!FormatCheck);
    email = emailCheck;
    
    do          // ป้อนวันที่ และเช็ครูปแบบว่าถูกต้องมั้ย อ้างอิงวันที่จาก 11/2023
    {
        system("cls");
        cout << "==== Customer Info ====\n\n";
        cout << "Firstname : " << firstname << endl;
        cout << "Lastname : " << lastname << endl;
        cout << "Email : " << emailCheck << endl;
        cout << "Order date (dd/mm/yy) : ";
        BlockInput(FALSE);
        cin >> checkDate;
        BlockInput(TRUE);
        FormatCheck = DateFormat_Check(checkDate);
        BlockInput(FALSE);
    } while (!FormatCheck);
    date = checkDate;

    UpdateID(OrderID, CustomerID);      // อัพเเดตรหัสลูกค้า และจำนวนออเดอร์
    int LastID = CustomerID;

    bool find=false;
    int findID=1;

    while (!find && CustomerID>1)       // ค้นหาว่าชื่อและนามสกุลที่ป้อนตรงกับฐานข้อมูลลูกค้าเดิมหรือไม่
    {
        const string CustomerFind = "C" + string((findID<100)?((findID<10)?"00":"0"):"") + to_string(findID) + ".dat";

        ifstream InCustomer(Path+CustomerPath+CustomerFind.c_str(), ios_base::in);
        if (InCustomer.is_open())
        {
            string line, head, colon, fName, lName;
            
            for (int i=0; i<3; i++)
                getline(InCustomer, line);
            istringstream checkCustomerName(line);

            checkCustomerName >> head >> colon >> fName >> lName;
            
            if (name == (fName+" "+lName))
            {
                find = true;
                CustomerID = findID;        // หากตรงกันจะใช้รหัสลูกค้าเดิม
            }

            findID++;
        }
        else
        {
            findID++;
        }
        InCustomer.close();

        if (findID==CustomerID)
            break;
    }

    ID = "C" + string((CustomerID<100)?((CustomerID<10)?"00":"0"):"") + to_string(CustomerID);

    while (!success)
    {
        do
        {
            // แสดงสินค้าในคลัง
            system("cls");
            Stock(pricePPU, stock, product);
            
            cout << "\n(Y=Confirm, X=Cancel, T=Cart)\n";        // ป้อน ID ของหมวดหมู่สินค้าที่แสดง เป็นตัวอักษร
            cout << "Choose Category ID : ";
            cin >> category;
            BlockInput(TRUE);
            category = toupper(category);

            if (category=='A')
                categoryID = 0;
            else if (category=='B')
                categoryID = 1;
            else if (category=='C')
                categoryID = 2;
            else if (category=='Y')     // ถ้ากด Y จะเป็นการยืนยันคำสั่งซื้อ
            {
                if (amountItem>0)
                {
                    char warnConfirm;

                    BlockInput(FALSE);
                    cout << "\nAre you sure to confirm order?\n";
                    cout << "Press Y=Yes or N=No to confirm : ";        // ถามซ้ำอีกครั้งว่าต้องการยืนยันจริงหรือไม่
                    cin >> warnConfirm;
                    BlockInput(TRUE);
                    warnConfirm = toupper(warnConfirm);
                    
                    if (warnConfirm=='Y')       // หากกด Y จะยืนยันและอัพเดตจำนวนสินค้าในคลัง ลดลงตามจำนวนที่ซื้อ
                    {    
                        if (amountItem>0)
                        {   
                            for (int i=0; i<3; i++)
                            {
                                for (int k=0; k<4; k++)
                                    stockDefault[i][k] = stock[i][k];
                            }

                            success = true;
                            confirm = true;
                            break;
                        }
                    }
                    else if (warnConfirm=='N')       // หากกด N จะไม่ยืนยัน และกลับไปเลือกสินค้าต่อ
                    {    
                        categoryID = 9;
                    }
                    else
                    {
                        cout << "\nConfirm fail.";
                        BlockInput(TRUE);
                        Sleep(2500);
                    }
                }
                else
                {
                    categoryID = 9;
                    cout << "\nCart is empty, please choose item.\n";       // หากเรากดยืนยันคำสั่งซื้อแค่ตะกร้าว่างเปล่าจะแสดงข้อความแจ้งเตือน
                    Sleep(3000);
                    BlockInput(FALSE);
                }
                
            }
            else if (category=='X')         // ถ้ากด X จะเป็นการยกเลิกคำสั่งซื้อ
            {
                char warnConfirm;

                BlockInput(FALSE);
                cout << "\nAre you sure to cancel order?\n";            // ถามซ้ำอีกครั้งว่าต้องการยกเลิกจริงหรือไม่
                cout << "Press Y=Yes or N=No to cancel : ";
                cin >> warnConfirm;
                BlockInput(TRUE);
                warnConfirm = toupper(warnConfirm);
                
                if (warnConfirm=='Y')           // หากกด Y จะยกเลิกและจำนวนสินค้าในคลังจะคืนกลับค่าเดิม
                { 
                    for(int i=0; i<3; i++)
                    {
                        for(int k=0; k<4; k++)
                            stock[i][k] = stockDefault[i][k];
                    }

                    success = true;
                    confirm = false;
                    break;
                }
                else if (warnConfirm=='N')      // หากกด N จะไม่ยกเลิก
                {    
                    categoryID = 9;
                }
                else
                {
                    cout << "\nCancel fail.";
                    BlockInput(TRUE);
                    Sleep(2500);
                }
            }
            else if (category=='T')         // ถ้ากด T จะเข้าไปที่ตะกร้า ซึ่งแสดงสินค้า จำนวน และราคาทั้งหมดของสินค้าที่่เลือก
            {
                Cart(amountItem, OrderID, cartProduct, cartAmount, cartPrice);
                BlockInput(FALSE);
            }
            else
            {
                categoryID = 9;
                cout << "\nInvalid category, try again.";       // ถ้า ID ไม่ถูกต้องจะให้ป้อนใหม่
                BlockInput(TRUE);
                Sleep(2500);
                BlockInput(FALSE);
            }
        } while (categoryID==9);


        if (category!='T' && categoryID!=9 && !success)
        {
            do
            {
                system("cls");
                Stock(pricePPU, stock, product);                // ถ้าเลือกหมวดหมู่สินค้าเสร็จแล้วก็จะให้ป้อน ID สินค้าที่แสดงเป็นตัวเลข
                cout << "\n(Y=Confirm, X=Cancel, T=Cart)\n";
                cout << "Choose Category ID : " << category << endl;
                BlockInput(FALSE);
                cout << "Choose Product ID : ";
                cin >> item;
                BlockInput(TRUE);

                if (item<1 || item>4)
                {
                    cout << "\nInvalid product, try again.";        // ถ้า ID ไม่ถูกต้องจะให้ป้อนใหม่
                    Sleep(2500);
                }
            } while (item<1 || item>4);
            item -= 1;

            do
            {
                system("cls");
                Stock(pricePPU, stock, product);                    // ถ้าเลือกหมวดหมู่สินค้าเสร็จแล้วก็จะให้ป้อนจำนวนสินค้าที่ต้องการ
                cout << "\n(Y=Confirm, X=Cancel, T=Cart)\n";
                cout << "Choose Category ID : " << category << endl;
                cout << "Choose Product ID : " << item+1 << endl;
                cout << "Enter Amount : ";
                BlockInput(FALSE);
                cin >> amount;
                BlockInput(TRUE);

                if (amount>0)
                {
                    if (amount>stock[categoryID][item])             // ถ้าป้อนจำนวนสินค้ามากกว่าที่มีในสต็อค จำนวนสินที่ป้อนจะเท่ากับจำนวนสินค้าที่เหลือในสต็อค หรือเท่ากับ 0
                    {
                        amount = stock[categoryID][item];
                        stock[categoryID][item] = 0;
                    }
                    else
                        stock[categoryID][item] -= amount;          // ถ้าป้อนจำนวนสินค้าน้อยกว่าหรือเท่ากับจำนวนสินค้าที่มีในสต็อค สต็อคก็จะถูกลบออกตามจำนวนที่ป้อน เพื่อแสดงจำนวนสินค้าในสต็อคแบบเรียลไทม์


                    bool cartDuplicate=false;
                    for (int i=0; i<amountItem; i++)
                    {
                        if (product[categoryID][item]==cartProduct[i])          // ถ้าสินค้าในสต็อคซ้ำกันจะแสดงผลค่าอันเดียว และเพิ่มจำนวนแทน
                        {
                            cartAmount[i] += amount;
                            cartDuplicate = true;
                            break;
                        }
                    }
                    if (!cartDuplicate)
                    {
                        cartProduct[amountItem] = product[categoryID][item];
                        cartPrice[amountItem] = pricePPU[categoryID][item];     // ถ้าไม่ซ้ำกันจะเพิ่มสินค้าเข้าให้ตะกร้าเลย
                        cartAmount[amountItem] = amount;
                        amountItem++;
                    }
                }
                else
                {
                    cout << "\nIncorrect quantity, try again.";     // ถ้าจำนวนสินค้าน้อยกว่า 0
                    Sleep(2500);
                }
            } while (amount<0);
            
            item = 0;
            Sleep(500);
        }
    }
    
    if (success)
    {   
        float totalOrder=0, total;

        // เมื่อเลือกสินค้าเสร็จแล้วก็จะสรุปรายการคำสั่งซื้อว่ายืนยันหรือยกเลิก โดยแสดงชื่อสินค้า จำนวน ราคา ภาษีมูลค่าเพิ่ม และราคาสุทธ
        if (confirm)
        {   // ยืนยัน
            system("cls");
            cout << "Sale Order #" << OrderID << " | "<< ID << endl << endl;
            cout << setfill('=') << setw(39) << " " << endl;
            cout << "No.  Product" << setfill(' ') << setw(17) << "P/U" << setfill(' ') << setw(9) << "Qty." << endl;
            cout << setfill('-') << setw(39) << " " << endl;
            
            for (int i=0; i<amountItem; i++)
            {
                cout << right << setw(2) << setfill(' ') << i+1 << "   " << left << setw(12) << setfill(' ') << cartProduct[i];
                cout << setfill(' ') << setw(12) << right << fixed << setprecision(2) << cartPrice[i] << right << setprecision(0) << setw(8) << cartAmount[i] << setfill(' ') << endl;
                
                totalOrder += cartPrice[i]*cartAmount[i];
            }  
            total = totalOrder+(totalOrder*(vat/100.0));

            cout << endl << setfill(' ') << setw(26) << right << fixed << setprecision(2) << "Price : " << right << setw(12) << totalOrder << endl;
            cout << setfill(' ') << setw(21) << right << setprecision(0) << "Vat " << vat << "% : " << right << setprecision(2) << setw(12) << totalOrder*(vat/100.0) << endl;
            cout << setfill(' ') << setw(26) << right << "Total : " << right << setw(13-(to_string(total).length()-3)) << "$" << total << setprecision(0) << endl;
            cout << setfill('=') << setw(39) << " " << endl;
            cout << "\nOrder Success.\n\n";
            
            // สร้างไฟล์และเขียนข้อมูลการสั่งซื้อของลูกค้าลงในไฟล์ที่เป็นชื่อรหัสูกค้า
            const string CustomerFile = ID+".dat";
            ofstream OutCustomer(Path+CustomerPath+CustomerFile.c_str(), ios_base::out | ios_base::app);
            if (OutCustomer.is_open())
            {
                ifstream InCustomer(Path+CustomerPath+CustomerFile.c_str(), ios_base::in);
                if (InCustomer.is_open())
                {
                    string line;
                    getline(InCustomer, line);
                    if (line.empty())
                    {
                        int lineLenght;
                        if (name.length()>email.length())
                            lineLenght = name.length();
                        else
                            lineLenght = email.length();
                        string lineD(8+((lineLenght>11)?lineLenght:11), '=');

                        OutCustomer << lineD << endl;
                        OutCustomer << left << setw(10) << "Custommer ID : "+ID << endl;
                        OutCustomer << "Name  : " << name << endl;
                        OutCustomer << "Email : " << email << endl;
                        OutCustomer << lineD << endl << endl;
                        OutCustomer << setw(14) << "Product" << right << setw(8) << "P/U" << right << setw(10) << "Qty."<< endl << endl;
                    }

                    while (getline(InCustomer, line))
                    {
                        if (line.empty())
                            break;
                    }
                    
                    for (int i=0; i<amountItem; i++)
                        OutCustomer << left << setw(14) << cartProduct[i] << right << setw(8) << fixed << setprecision(2) << cartPrice[i] << setprecision(0) << right << setw(10) << cartAmount[i] << endl;
                }
                InCustomer.close();
            }
            else
                cout << CustomerFile << " : not accessible\nUnable to access customer data files." << endl;
            OutCustomer.close();

            // สร้างไฟล์และเขียนวันที่ และยอดการสั่งซื้อของวันที่ซื้อสินค้าลงในไฟล์เก็บข้อมูลการซื้อแต่ละวัน
            ofstream OutLog(Path+DailyLog.c_str(), ios_base::out | ios_base::app);
            if (OutLog.is_open())
            {
                ifstream InLog(Path+DailyLog.c_str(), ios_base::in);
                if (InLog.is_open())
                {
                    string line;
                    getline(InLog, line);
                    if (line.empty())
                        OutLog << "Date" << right << setw(28) << "Total" << endl << endl;
                    OutLog << date << right << setw(24) << fixed << setprecision(2) << total << endl;
                }
                InLog.close();
            }
            else
                cout << DailyLog << " : not accessible\nUnable to access the order record file." << endl;
            OutLog.close();
            
            // สร้างไฟล์และเขียนชื่อสินค้า และจำนวนในไฟล์ที่เป็นชื่อตามวันที่ที่สั่งซื้อของแต่ละวัน
            date[2]='_', date[5]='_';
            const string DailyFile = date+".dat";
            ofstream OutDaily(Path+DailyPath+DailyFile.c_str(), ios_base::out | ios_base::app);
            if (OutDaily.is_open())
            {
                ifstream InDaily(Path+DailyPath+DailyFile.c_str(), ios_base::in);
                if (InDaily.is_open())
                {
                    string line;
                    getline(InDaily, line);
                    if (line.empty())
                    {
                        OutDaily << left << setw(14) << "Product" << right << setw(10) << "Qty." << endl << endl;
                    }
                    for (int i=0; i<amountItem; i++)
                        OutDaily << left << setw(14) << cartProduct[i] << right << setw(9) << cartAmount[i] << endl;      
                }
                OutDaily.close();
            }
            else
                cout << DailyFile << " : not accessible\nUnable to access daily record file." << endl;
            OutDaily.close();

            Update = false;
        }
        else
        {   // ยกเลิก
            system("cls");
            cout << "Sale Order #" << OrderID << endl << endl;
            cout << setfill('*') << setw(39) << " " << endl;
            cout << "No.  Product" << setfill(' ') << setw(17) << "P/U" << setfill(' ') << setw(9) << "Qty." << endl;
            cout << setfill('-') << setw(39) << " " << endl;

            for(int i=0; i<amountItem; i++)
            {
                cartAmount[i]=0;
                cout << right << setw(2) << setfill(' ') << i+1 << "   " << left << setw(12) << setfill(' ') << cartProduct[i];
                cout << setfill(' ') << setw(12) << right << fixed << setprecision(2) << cartPrice[i] << right << setprecision(0) << setw(8) << cartAmount[i] << setfill(' ') << endl;
                
                totalOrder += cartPrice[i]*cartAmount[i];
            }  
            total = totalOrder+(totalOrder*(vat/100.0));

            cout << endl << setfill(' ') << setw(29) << right << fixed << setprecision(2) << "Price : " << right << setw(11) << totalOrder << endl;
            cout << setfill(' ') << setw(24) << right << setprecision(0) << "Vat " << vat << "% : " << right << setprecision(2) << setw(11) << totalOrder*(vat/100.0) << endl;
            cout << setfill(' ') << setw(29) << right << "Total : " << right << setw(12-(to_string(total).length()-3)) << "$" << total << setprecision(0) << endl;
            cout << setfill('*') << setw(39) << " " << endl;
            cout << "\nOrder Cancel.\n\n";

            CustomerID--;
        }

        // อัพเดตสต็อค
        ofstream OutStock(Path+StockFile.c_str(), ios_base::out | ios_base::trunc);
        if (OutStock.is_open())
        {
            OutStock << left << setw(15) << "Product" << "  " << "  Price" << "\t\t" << "Stock\n\n";
            for (int i=0; i<3; i++)
            {
                for (int k=0; k<4; k++)
                {
                    OutStock << left << setw(15) << product[i][k] << "  " << right << setw(7) << fixed << setprecision(2) << pricePPU[i][k] << "\t\t" << setw(5) << setprecision(0) << stock[i][k] << endl;
                }
                if(i<2)
                    OutStock << endl;
            }
        }
        else
        {
            cout << StockFile << " : not accessible\nUnable to access product information in the warehouse." << endl;
        }
        OutStock.close();
    }

    //อัพเดตรหัสลูุกค้า และจำนวนออเดอร์
    CustomerID = LastID;
    ofstream OutID(Path+ID_File.c_str(), ios_base::out | ios_base::app);
    if (OutID.is_open())
        OutID << right << setw(5) << OrderID << "\t\t" << setw(7) << CustomerID << endl;
    else
        cout << ID_File << " : not accessible\nUnable to access ID log file." << endl;
    OutID.close();


    BlockInput(FALSE);
    system("pause");
    system("cls");
}


void Cart(int amountItem, int OrderID, string cartProduct[24], int cartAmount[24], float cartPrice[24])             // ตะกร้าสินค้า
{
    float totalCart=0;

    system("cls");
    cout << "Products in the cart\n\n";
    cout << setfill('-') << setw(39) << " " << endl;
    cout << "No.  Product" << setfill(' ') << setw(17) << "P/U" << setfill(' ') << setw(9) <<"Qty." << endl;
    cout << setfill('-') << setw(39) << " " << endl;
    
    if (amountItem>0)
    {
        for(int i=0; i<amountItem; i++)
        {
            cout << right << setw(2) << setfill(' ') << i+1 << "   " << left << setw(12) << setfill(' ') << cartProduct[i];
            cout << setfill(' ') << setw(12) << right << fixed << setprecision(2) << cartPrice[i] << setfill(' ') << right << setprecision(0) << setw(9) << cartAmount[i] << setfill(' ') << endl;
            
            totalCart += cartPrice[i]*cartAmount[i];
        }
    }
    else
        cout << "Cart is empty\n";

    cout << endl << setfill(' ') << setw(29) << right << "Price : " << right << setprecision(2) << setw(10-(to_string(totalCart).length()-3)) << "$" << totalCart << setprecision(0) << endl;
    cout << setfill('-') << setw(39) << " " << endl << endl;
    
    
    BlockInput(FALSE);
    system("pause");
}
