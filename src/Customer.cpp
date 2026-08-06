#include "Customer.h"
#include "Validation.h"   // ใช้ NoData, NotFound

//#############################################################################
//                          CUSTOMER DATA MENAGEMENT                          ระบบการจัดการข้อมูลลูกค้า
//#############################################################################


void CustomerData(int CustomerID)
{
    string checkID;
    string line, head, colon, fName, lName, email;


    while (checkID!="0")
    {
        cout << "Customer Data Management\n\n";

        if (CustomerID>1)       // ถ้ารหัสลูกค้ามากกว่า 1 จะโชว์รหัสลูกค้าทั้งหมด และสามารถเข้าไปดูรายละเอียดได้
        {
            int emailLenght=0, nameLenght=0;

            for (int i=1; i<=CustomerID; i++)
            {
                const string CustomerFind = "C" + string((i<100)?((i<10)?"00":"0"):"") + to_string(i) + ".dat";

                ifstream InCustomer(Path+CustomerPath+CustomerFind.c_str(), ios_base::in);
                if (InCustomer.is_open())
                {
                    for (int i=0; i<3; i++)
                        getline(InCustomer, line);
                    istringstream LenghtName(line);

                    LenghtName >> head >> colon >> fName >> lName;
                    if (nameLenght < (fName+" "+lName).length())
                        nameLenght = (fName+" "+lName).length();

                    InCustomer >> head >> colon >> email;
                    if (emailLenght < email.length())
                        emailLenght = email.length();
                }
                InCustomer.close();
            }
            
            string lineEq(12+nameLenght+emailLenght, '='), lineD(12+nameLenght+emailLenght, '-');

            cout << lineEq << endl;
            cout << "ID  \t" << left << setfill(' ') << setw(nameLenght+4) << "Name" << "Email\n";
            cout << lineD << endl;


            for (int i=1; i<=CustomerID; i++)
            {
                const string CustomerList = "C" + string((i<100)?((i<10)?"00":"0"):"") + to_string(i) + ".dat";

                ifstream InCustomerList(Path+CustomerPath+CustomerList.c_str(), ios_base::in);
                if (InCustomerList.is_open())
                {
                    for (int i=0; i<3; i++)
                        getline(InCustomerList, line);
                    istringstream CustomerName(line);

                    CustomerName >> head >> colon >> fName >> lName;
                    cout << left << setfill(' ') << setw(4) <<"C"+string((i<100)?((i<10)?"00":"0"):"")+to_string(i);
                    cout << "\t" << setw(nameLenght+4) << fName+" "+lName;
                    InCustomerList >> head >> colon >> email;
                    cout << email << endl;
                }
                InCustomerList.close();
            }
            
            // ป้อนรหัาลูกค้าที่ต้องการดูรายละเอียด
            cout << endl << lineEq << endl;
            cout << "\n(0=Exit)";
            cout << "\nInput Customer ID : C";
            cin >> checkID;
            BlockInput(TRUE);

            // เช็คว่าใส่เลขถูกต้องหรือไม่
            for (int i=0; i<checkID.length(); i++)
            {
                if (!isdigit(checkID[i]))
                {
                    checkID="0";
                    break;
                }
            }

            if (checkID!="0" && checkID.length()<=3)
            {
                Sleep(800);
                cout << "\nSearching ";
                for(int i=0; i<3; i++)
                {
                    Sleep(500);
                    cout << ".";
                }
                Sleep(2000);
                system("cls");
                
                const string CustomerInfo = "C" + string((stoi(checkID)<100)?((stoi(checkID)<10)?"00":"0"):"") + to_string(stoi(checkID)) + ".dat";

                // นำรหัสลูกค้าที่ป้อนไปค้นค้าชื่อไฟล์ หากเจอชื่อจะแสดงข้อมูลลูกค้า รายการสินค้าที่ซื้อ และยอดรวมสั่งซื้อ
                ifstream InCustomerInfo(Path+CustomerPath+CustomerInfo.c_str(), ios_base::in);
                if (InCustomerInfo.is_open())
                {
                    int qty, index=0, totalQty[12]={0};
                    float itemPrice, totalPrice=0, price[12], totalPurchase;
                    string lineText, item, product[12], lineEq(32,'=');


                    InCustomerInfo >> lineText;
                    for (int i=0; i<3; i++)
                        getline(InCustomerInfo, line);
                    istringstream CustomerName(line);

                    CustomerName >> head >> colon >> fName >> lName;
                    cout << left << setw(10) << "Custommer ID : C" + string((stoi(checkID)<100)?((stoi(checkID)<10)?"00":"0"):"") + to_string(stoi(checkID)) << endl;
                    cout << "Name  : " << fName+" "+lName << endl;
                    InCustomerInfo >> head >> colon >> email;
                    cout << "Email : " << email << endl;
                    cout << lineEq << endl;
                    cout << setw(14) << setfill(' ') << "Product" << right << setw(8) << "P/U" << setw(10) << "Qty."<< endl;
                    cout << setfill ('-') << setw(32) << "" << setfill(' ') << endl;

                    for (int i=0; i<5; i++)
                        getline(InCustomerInfo, line);

                    while (InCustomerInfo >> item >> itemPrice >> qty)
                    {
                        bool duplicateItem=false;
                        for (int i=0; i<sizeof(product)/sizeof(product[0]); i++)
                        {
                            if (item==product[i])
                            {
                                duplicateItem = true;
                                totalQty[i] += qty;
                                break;
                            }
                        }

                        if (!duplicateItem)
                        {
                            product[index] = item;
                            price[index] = itemPrice;
                            totalQty[index] += qty;
                            index++;
                        }                        
                    }

                    for (int i=0; i<index; i++)
                    {
                        cout << left << setw(14) << product[i] << right << setw(8) << fixed << setprecision(2) << price[i] << setprecision(0) << setw(9) << totalQty[i] << endl;
                        totalPrice += price[i]*totalQty[i];        
                    }
                    totalPurchase = totalPrice+(totalPrice*(vat/100.0));

                    cout << endl << setfill(' ') << setw(20) << right << "Total : " << right << setw(13-(to_string(totalPurchase).length()-3)) << "$" << setprecision(2) << totalPurchase << setprecision(0) << endl;
                    cout << lineEq << endl << endl;
                }
                else
                    NotFound("ID");     // ถ้าไม่เจอจะแสดงผลว่าไม่พบรหัสลูกค้าที่ป้อน
                InCustomerInfo.close();

                BlockInput(FALSE);
                system("pause");
                system("cls");
            }
            else
                system("cls");      // หากกด 0 จะออกจากเมนู
        }
        else
        {
            NoData();   // ถ้ารหัสลูกค้าเป็น 1 หรือน้อยกว่าจะไม่มีข้อมูลลูกค้าแสดง
            break;
        }
    }
}
