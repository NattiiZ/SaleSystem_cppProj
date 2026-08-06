#include "Globals.h"
#include "Auth.h"
#include "Stock.h"
#include "Sell.h"
#include "Customer.h"
#include "Report.h"

//#############################################################################
//-------------------------------     MAIN     -------------------------------
//#############################################################################


int main()
{   
    bool Update=true;
    int OrderID, CustomerID;
    int stockDefault[3][4], stock[3][4];
    float pricePPU[3][4];
    string  product[3][4];

    // สร้างโฟล์เดอร์จัดเก็บข้อมูล
    string sysOut = "mkdir "+FolderName+" && cd "+FolderName+" && md "+CustomerFolder+" "+DailyFolder;
    const char *cmd = sysOut.c_str();
    system(cmd);
    system("cls");

    CheckStock(stockDefault, stock, product, pricePPU);     // เช็คและอัพเดตสต็อค
    UpdateID(OrderID, CustomerID);                          // เช็คและอัพเดตรหัสลูกค้า จำนวนออเดอร์

    bool Main = MainLogin();    // เข้าเมนูล็อคอิน
    if (Main)
    {
        char menu, exit;
        do
        {

            cout << "======== Online Sales ========\n" << endl;
            cout << "1) Sell Product" << endl;
            cout << "2) Warehouse Management" << endl;
            cout << "3) Customer Data Management" << endl;
            cout << "4) Dialy Report" << endl;
            cout << "0) Logout" << endl;
            cout << "X) Exit Program" << endl;
            cout << "\n" << setfill('=') << setw(31) << " " << endl << endl;
            cout << "Choose menu : ";
            cin >> menu;
            BlockInput(TRUE);
            menu = toupper(menu);

            switch (menu)
            {   
                case '1':
                    system("cls");
                    BlockInput(FALSE);
                    Sell(pricePPU, OrderID, stock, stockDefault, product, CustomerID, Update);
                    system("cls");
                    break;

                case '2':
                    system("cls");
                    BlockInput(FALSE);
                    Stock(pricePPU, stock, product);
                    cout << endl;
                    system("pause");
                    system("cls");
                    break;

                case '3':
                    system("cls");
                    BlockInput(FALSE);
                    CustomerData(CustomerID);
                    system("cls");
                    break;
                    
                case '4':
                    system("cls");
                    BlockInput(FALSE);
                    Report(CustomerID, OrderID, Update);
                    system("cls");
                    break;

                case '0':
                    system("cls");
                    BlockInput(FALSE);
                    Login();
                    break;

                case 'X':
                    cout << "\nAre you sure to exit?\n";
                    cout << "Press \'Y\' to confirm or \'N\' to cancel : ";
                    cin >> exit;
                    BlockInput(TRUE);
                    exit = toupper(exit);
                    system("cls");
                    break;
                
                default:
                    cout << "\nInvalid menu, please try again.";
                    BlockInput(TRUE);
                    Sleep(2500);
                    BlockInput(FALSE);
                    system("cls");
            }
        } while (exit!='Y');
    }
    
    system("cls");
    cout << "Exiting Program ...\n\n";
    Sleep(1000);
    for (int i=0; i<3; i++)
    {
        cout << ".\n";
        Sleep(800);
    }
    Sleep(200);
    cout << "Exit!\n";
    Sleep(800);

    
    cout << endl;
    system("pause");
    return 0;
}
