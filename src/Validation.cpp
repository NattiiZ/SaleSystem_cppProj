#include "Validation.h"

//#############################################################################
//                             DISPLAY CHECK
//#############################################################################


void NoData()           // ข้อมูลว่างเปล่า
{
    cout << setfill('*') << setw(39) << " " << endl;
    cout << " No customer order information found.\n";
    cout << setfill('*') << setw(39) << " " << endl << endl;
    system("pause");
}


void NotFound(string type)      // ไม่พบข้อมูลที่ค้นหา
{
    cout << setfill('*') << setw(24) << " " << endl;
    cout << " This " << type << " was not found.\n";
    cout << setfill('*') << setw(24) << " " << endl << endl;
}


bool DateFormat_Check(string checkDate)         // เช็ครูปแบบวันที่
{
    bool result = false;
    string dd, mm, yy;
    int yearNow = 2023;      // ปี สามารถตั้งได่ (2010-2023)

    if (checkDate.length() == 8)
    {

        dd += checkDate[0];
        dd += checkDate[1];
        mm += checkDate[3];
        mm += checkDate[4];
        yy += checkDate[6];
        yy += checkDate[7];
        int day = stoi(dd), month = stoi(mm), year = stoi(yy);
        

        int maxDay, monthNow=12;
        if (year==(2000-yearNow))
            monthNow=11;


        if (month==2)
        {
            int y = 2000 + year;

            if ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0)
                maxDay = 29;
            else
                maxDay = 28;
        }
        else if (month == 4 || month == 6 || month == 9 || month == 11)
            maxDay = 30;
        else
            maxDay = 31;
        

        if ((checkDate.length()!=8) || (day<1 || day>maxDay) || (month<1 || month>monthNow) || (year<10 || year>23) || (checkDate[2]!='/') || (checkDate[5]!='/'))
        {
            cout << "\nInvalid date format, try again.";
            BlockInput(TRUE);
            Sleep(2500);
            BlockInput(FALSE);
            system("cls");
        }
        else
            result = true;
    }

    if (checkDate.length() != 8)
    {
        cout << "\nInvalid date format, try again.";
        Sleep(2000);
    }

    return result;
}


bool NameFormat_Check(string Name, string type)         // ตรวจสอบรูปแบบชื่อและนามสกุล
{
    bool result = false;
    int upper=0, lower=0,number=0, special=0;
    
    for (int i=0; i<Name.length(); i++)
    {
        if (Name[i] >= 'A' && Name[i] <= 'Z')
            upper++;
        else if (Name[i] >= 'a' && Name[i] <= 'z')
            lower++;
        else if (Name[i]>= '0' && Name[i]<= '9')
            number++;
        else
            special++;
    }

    if ((Name[0] >= 'A' && Name[0] <= 'Z')&&(upper==1 && lower!=0 && number==0 && special==0))
        result = true;
    else
    {
        cout << "\nInvalid " << type << " format, try again.";
        BlockInput(TRUE);
        Sleep(2500);
        BlockInput(FALSE);
        system("cls");
    }


    return result;
}


bool EmailFormat_Check(string emailCheck)           // ตรวจสอบรูปแบบอีเมล
{
    bool result=false, charFirst=false, lastChar=false;
    int At=0, Dot=0, lastAt, lastDot, BeforeAt, special=0;
    
    charFirst = (emailCheck[0] >= 'a' && emailCheck[0] <= 'z');
    
    for (int i=0; i<emailCheck.length(); i++)
    {
        if (emailCheck[i]=='@')
        {
            At++;
            lastAt = i+1;
            BeforeAt = i;
        }
    }

    for (int i=lastAt; i<emailCheck.length(); i++)
    {
        if ((emailCheck[i]=='.') && i>lastAt)
        {
            Dot++;
            lastDot = i;
        }
    }

    for (int i=lastDot; i<emailCheck.length(); i++)
    {
        lastChar = (emailCheck[i] >= 'a' && emailCheck[i] <= 'z');
    }

    for (int i=0; i<BeforeAt; i++)
    {
        if ((!isalpha(emailCheck[i]) && !isdigit(emailCheck[i]) && emailCheck[i]!='.'))
            special++;
    }

    if ((charFirst=true) && (lastChar=true) && special==0 && At==1 && Dot>=1 && islower(emailCheck[emailCheck.length()-1]))
    {
        result = true;
    }
    else
    {
        cout << "\nInvalid email format, try again.";
        BlockInput(TRUE);
        Sleep(2500);
        BlockInput(FALSE);
        system("cls");
    }

    return result;
}