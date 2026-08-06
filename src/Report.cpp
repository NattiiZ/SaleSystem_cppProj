#include "Report.h"
#include "Validation.h"   // ใช้ NoData, DateFormat_Check

//#############################################################################
//                              DAILY REPORT                                  ระบบรายงานยอดขายรายวัน
//#############################################################################


void Report(int CustomerID, int OrderID, bool Update)
{
    // จะอัพเดตทุกทั้งที่ซื้อสินค้าเสร็จ เพื่อจะได้เห็นข้อมูลล่าสุด
    if (!Update)
        CustomerID += 1;

    const int size = CustomerID;
    bool format=false, exit=false;
    int duplicate[size], count[size];
    float totalSale[size];
    string checkDate, dateList[size];

    
    if (CustomerID>1)
    {
        // อ่านไฟล์บันทึกยอดขายแต่ละวัน เพื่อเอามาเก็บไว้
        ifstream InLog(Path+DailyLog.c_str(), ios_base::in);
        if (InLog.is_open())
        {
            int index=0;
            float Sale;
            string line, Date;

            getline(InLog, line), getline(InLog, line);
            while (InLog >> Date >> Sale)
            {
                dateList[index] = Date;
                totalSale[index] = Sale;
                index++;
            }
        }
        else
            cout << DailyLog << " : not accessible\nUnable to access daily log file." << endl;


        // เปรียบเทียบว่าถ้าหากซ้ำกันจะแสดงแต่อันเดียว
        for (int i=0; i<CustomerID; i++)
            count[i] = 1;

        for (int i=0; i<size-1; i++)
        {
            for (int k=1; k<size-i; k++)
            {
                if (dateList[i]==dateList[k+i])
                {
                    duplicate[k+i] = k+i;
                    totalSale[i] += totalSale[k+i];
                    count[i]++;
                }
            }
        }

        // แสดงวันที่ จำนวนออเดอร์ของแต่ละวัน และยอดขายรวม
        while (!exit)
        {
            do {
                system("cls");
                cout << "Daily Report\n\n";

                cout << setfill('=') << setw(38) << " " << setfill(' ') << endl;
                cout << "   Date" << right << setw(13) << "Order" << setw(16) << "Total Sale" << endl;
                cout << setfill('=') << setw(38) << " " << setfill(' ') << endl;
                for (int i=0; i<size-1; i++)
                {
                    if (i!=duplicate[i] || i==0)
                    {
                        cout << " " << dateList[i] << right << setw(10) << count[i] << right << setw(17) << fixed << setprecision(2) << totalSale[i] << setprecision(0) << endl;
                    }

                }
                cout << setfill('-') << setw(38) << " " << setfill(' ') << endl;

                // ป้อนวันที่เพื่อดูรายละเอียดเพิ่มเติม
                cout << "\n(0=Exit)";
                cout << "\nInput Date (dd/mm/yy): ";
                cin >> checkDate;
                BlockInput(TRUE);
                if (checkDate!="0")
                    format = DateFormat_Check(checkDate);

            } while (checkDate!="0" && !format);


            if (checkDate!="0")
            {
                Sleep(800);
                cout << "\nSearching ";
                for(int i=0; i<3; i++)
                {
                    Sleep(500);
                    cout << ".";
                }
                cout << "\n\n";
                Sleep(2000);
                system("cls");

                // ค้นหาไฟล์จากวันที่ที่ป้อน
                const int amountItem = OrderID;
                int totalQty[amountItem], duplicateItem[amountItem]={OrderID};
                string allProduct[amountItem];

                // หากเจอจะเปิดไฟล์และเก็ยข้อมูลไว้
                checkDate[2] = '_', checkDate[5] = '_';
                const string DateFile = checkDate+".dat";
                ifstream InDaily(Path+DailyPath+DateFile.c_str(), ios_base::in);
                if (InDaily.is_open())
                {
                    int amount=0, qty;
                    string line, Product;

                    getline(InDaily, line), getline(InDaily, line);
                    while (InDaily >> Product >> qty)
                    {
                        allProduct[amount] = Product;
                        totalQty[amount] = qty;
                        amount++;
                    }

                    // หากสินค้าซ้ำกันจะแสดงแค่อันเดียว และแสดงเป็นจำนวนแทน
                    for (int i=0; i<amount; i++)
                    {
                        for (int k=1; k<amount-i; k++)
                        {
                            if (allProduct[i]==allProduct[k+i])
                            {
                                duplicateItem[k+i] = k+i;
                                totalQty[i] += totalQty[k+i];
                            }
                        }
                    }


                    // แสดงรายละเอียดการซื้อของวันที่ที่ป้อน
                    string lineEq(24, '='), lineD(24, '-');
                    checkDate[2] = '/', checkDate[5] = '/';

                    cout << "Sale in : " << checkDate << endl << endl;
                    cout << lineEq << endl;
                    cout << left << setw(14) << "Product" << right << setw(10) << "Qty." << endl;
                    cout << lineEq << endl;
                    for (int i=0; i<amount; i++)
                    {
                        if (i!=duplicateItem[i])
                            cout << left << setw(14) << allProduct[i] << right << setw(9) << totalQty[i] << endl;
                    }
                    cout << lineD << endl << endl;

                    cout << "Total Sale : ";
                    for (int i=0; i<size; i++)
                    {
                        if (checkDate==dateList[i])
                        {
                            
                            cout << right << setw(13-(to_string(totalSale[i]).length()-3)) << "$" << setprecision(2) << totalSale[i] << endl << endl;
                            break;
                        }
                    }
                }
                else
                    cout << DailyFolder << " : not accessible\nUnable to access daily record file." << endl;

                system("pause");
                system("cls");
            }
            else
                exit = true;        // หากกด 0 จะออกจากเมนู
            
        }
    }
    else
    {
        cout << "Daily Report\n\n";
        NoData();   // ถ้ารหัสลูกค้าเป็น 1 หรือน้อยกว่าจะไม่มีข้อมูลลูกค้าแสดง
    }
}
