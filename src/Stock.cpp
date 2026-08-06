#include "Stock.h"

//#############################################################################
//                          WAREHOUSE MANAGEMENT                              ระบบจัดการสต็อคสินค้า
//#############################################################################


void Stock(float pricePPU[3][4], int stock[3][4], string product[3][4])
{
    string line(39, '=');

    cout << "Product in stock\n\n";
    cout << line << endl;
    cout << "ID   Specification" << setfill(' ') << setw(12) << "Price" << setfill(' ') << setw(9) <<"Stock" << endl;
    cout << line << endl;

    char ID[] = {'A', 'B', 'C'};
    for (int i=0; i<3; i++)
    {   
        cout << ID[i] << ")   " << CategoryList[i] << endl << endl;     // แสดงหมวดหมู่สินค้า
        
        // แสดงชื่อสินค้า ราคาต่อหน่วย และจำนวนสินค้าในสต็อค
        for(int k=0; k<4; k++)
        {
            cout << " " << k+1 << "   " << left << setw(12) << setfill(' ') << product[i][k];
            cout << right << fixed << setprecision(2) << setw(13) << pricePPU[i][k] << setprecision(0) << setfill(' ') << right << setw(9) << stock[i][k] << setfill(' ') << endl;
        }
        cout << setfill('-') << setw(40) << " " << endl;

    }
}


void CheckStock(int stockDefault[3][4], int stock[3][4], string product[3][4], float pricePPU[3][4])        // เช็คสต็อค
{
    int error=0, soldout=0;
    int productStock;
    float productPrice;
    string productName;
    string line;


    ofstream OutStock(Path+StockFile.c_str(), ios_base::out | ios_base::app);           // สร้างไฟล์เก็บสินค้าในคลัง
    if (OutStock.is_open())
    {
        ifstream InStock(Path+StockFile.c_str(), ios_base::in);
        if (InStock.is_open())
        {            
            string line;

            getline(InStock, line);
            if (line.empty())           // ถ้าไฟล์ว่างเปล่าจะทำการสุ่มจำนวนสินค้าแต่ละอัน และเขียนลงไปในไฟล์
            {
                srand(time(NULL));
                for(int i=0; i<3; i++)
                {
                    for(int k=0; k<4; k++)
                    {
                        stockDefault[i][k] = 75+rand()%(125-75+1);
                        stock[i][k] = stockDefault[i][k];
                    }
                }
                
                OutStock << left << setw(14) << "Product" << right << setw(8) << "Price" << setw(10) << "Stock\n\n";
                for (int i=0; i<3; i++)
                {
                    for (int k=0; k<4; k++)
                    {
                        OutStock << left << setw(14) << ProductAdd[i][k] << right << setw(8) << fixed << setprecision(2) << PriceAdd[i][k] << setw(10) << setprecision(0) << stock[i][k] << endl;
                    }
                    if(i<2)
                        OutStock << endl;
                }
            }
            else
            {
                while (InStock >> productName >> productPrice >> productStock)      // เช็คสต็อคว่าจำนวนสินค้าหมดหรือมี Error หรือไม่
                {
                    if (productStock > 125 || productStock < 0)
                        error++;
                    else if (productStock == 0)
                        soldout++;
                }
            }
        }
        InStock.close();
    }
    else
    {
        cout << StockFile << " : not accessible\nUnable to access product information in the warehouse." << endl;
    }
    OutStock.close();


    if (error>=3 || soldout>=4)         // หากจำนวนสินค้าหมดหรือมี Error จะสุ่มและเขียนขึ้นมาใหม่
    {
        string sysOut = "cd "+Path+" && del \""+StockFile+"\" && cd..";
        const char *cmd = sysOut.c_str();
        system(cmd);
        CheckStock(stockDefault, stock, product, pricePPU);
        system("cls");
    }


    ifstream InStock(Path+StockFile.c_str(), ios_base::in);         // เปิดไฟล์สต็อคสินค้าเพื่อเก็บข้อมูลไปใช้งาน
    if (InStock.is_open())
    {
        int i = -1, k = 0;

        getline(InStock, line);
        while (getline(InStock, line))
        {
            if (line.empty())
                i++, k = 0;

            istringstream productList(line);
            while (productList >> productName >> productPrice >> productStock)
            {
                product[i][k] = productName;
                pricePPU[i][k] = productPrice;
                stock[i][k] = productStock;
                k++;
            }
        }
    }
    InStock.close();
}


void UpdateID(int &OrderID, int &CustomerID)            // อัพเดตรหัสลูกค้า และจำนวนออเดอร์
{
    ofstream OutID(Path+ID_File.c_str(), ios_base::out | ios_base::app);
    if (OutID.is_open())
    {
        ifstream InID(Path+ID_File.c_str(), ios_base::in);
        if (InID.is_open())
        {
            string line;
            getline(InID, line);
            if (line.empty())           // หากไฟล์ว่างเปล่าจะเขียนค่าเริ่มต้นให้คือ 0
            {
                OutID << "OrderID" << "\t\t" << "CustomerID" << endl << endl;
                OutID << right << setw(5) << 0 << "\t\t" << setw(7) << 0 << endl;
                OrderID = 1;
                CustomerID = 0;
            }
            else
            {
                int order_id, customer_id;      // อัพเดตรหัสลูกค้า และจำนวนออเดอร์ทุกครั้งเมื่อเปิดโปรแกรมหรือซื้อสินค้าเสร็จ

                while (!InID.eof())
                {
                    InID >> order_id >> customer_id;
                    OrderID = order_id+1;
                    CustomerID = customer_id+1;
                }
            }
        }
        InID.close();
    }
    else
        cout << ID_File << " : not accessible\nUnable to access ID log file." << endl;
    OutID.close();
}
