#include "Auth.h"

//#############################################################################
//                                LOGIN / REGISTER                            ระบบล็อคอิน / สมัครสมาชิก
//#############################################################################


bool MainLogin()            // หน้าหลักให้เลือกเข้าสู่ระบบ หรือสมัครบัญชี
{
    bool resultReturn;
    char LoginMenu;


    ofstream OutAccount(Path+AccountFile.c_str(), ios_base::out | ios_base::app);       // สร้างไฟล์เพื่อเก็บบัญชีผู้ใช้งาน หากไฟล์ว่างเปล่าจะกำหนดบัญชีผู้ใช้งานให้ คือ Username:admin และ Password:root123
    if (OutAccount.is_open())
    {
        ifstream InAccount(Path+AccountFile.c_str(), ios_base::in);
        if (InAccount.is_open())
        {
            string line;

            getline(InAccount, line);
            if (line.empty())
            {
                OutAccount << left << setw(20) << "Username" << "  " << "Password\n\n";
                OutAccount << left << setw(20) << "admin" << "  " << "root123\n";
            }
        }
        InAccount.close();
    }
    else
        cout << AccountFile << " : not accessible\nUnable to access user account database." << endl;
    OutAccount.close();

    do
    {
        system("cls");
        cout << setfill('=') << setw(25) << "\n\n";
        cout << " 1. Login\n\n 2. Register\n\n 3. Exit Program\n\n";
        cout << setfill('=') << setw(25) << "\n\n";
        cout << "Please choose menu : ";
        cin >> LoginMenu;
        BlockInput(TRUE);

        switch (LoginMenu)
        {
            case '1':
                system("cls");
                resultReturn = Login();
                break;

            case '2':
                system("cls");
                Register();
                break;

            case '3':
                resultReturn = false;
                break;

            default:
                cout << "\nInvalid menu, try again.\n";
                Sleep(2500);
                system("cls");
        }
        if (resultReturn)
            break;
    } while (LoginMenu!='3');
    
    return resultReturn;
}


bool Login()            // เมนูล็อคอิน
{   
    bool resultReturn, success=false, foundUser=false;
    int count=1;
    int tryLogin=3;         // ตั้งค่าจำนวนครั้งที่เข้าสู่ระบบได้
    string userIn, passIn;


    cout << "=========== Login ===========\n"<< endl;
    while (!success && count<=3)
    {
        cout << "Username : ";
        BlockInput(FALSE);
        cin >> userIn;          // ป้อนชื่อผู้ใช้งาน
        BlockInput(TRUE);

        ifstream InAccount(Path+AccountFile.c_str(), ios_base::in);     // เปิดไฟล์เก็บข้อมูลผู้ใช้งานมาอ่านว่าชื่อผู้ใช้งานตรงกับบัญชีผู้ใช้งานที่มีในฐานข้อมูลหรือไม่
        if (InAccount.is_open())
        {
            string user, pass;

            while (InAccount >> user >> pass)
            {   
                if (userIn==user)
                {
                    count = 1;
                    foundUser = true;
                    cout << "Password : ";
                    BlockInput(FALSE);
                    cin >> passIn;
                    BlockInput(TRUE);

                    if (passIn==pass)
                    {
                        success = true;
                        break;
                    }

                    if (!success)
                    {
                        count++;
                        cout << "\nIncorrect Password, try agian\n" << endl;
                        BlockInput(TRUE);
                        Sleep(2500);
                        BlockInput(FALSE);
                        system("cls");
                        do
                        {
                            cout << "=========== Login ===========\n"<< endl;       // ถ้าชื่อผู้ใช้ตรงกับบัญชีผู้ใช้ในฐานข้อมูลให้ป้อนรหัสผ่าน
                            cout << "Username : " << userIn << endl;
                            cout << "Password : ";
                            BlockInput(FALSE);
                            cin >> passIn;
                            BlockInput(TRUE);

                            if (passIn==pass)
                            {
                                success = true;
                                break;
                            }
                            
                            if (!success)
                            {
                                count++;

                                if (count>tryLogin)
                                    cout << "\nIncorrect Password\n";           // ถ้ารหัสผ่านไม่ถูกต้องจะขึ้นแจ้งเตือน
                                else
                                {
                                    cout << "\nIncorrect Password, try agian\n" << endl;
                                    BlockInput(TRUE);
                                    Sleep(2500);
                                    BlockInput(FALSE);
                                    system("cls");
                                }
                            }
                            else
                                break;

                        } while (!success && count<=tryLogin);

                        if (count>tryLogin)
                            break;
                    }
                    else
                        break;
                }
            }
            InAccount.close();

            if (!foundUser)
            {
                count++;

                if (count>tryLogin)
                    cout << "\nInvalid Username\n";             // ถ้าชื่อผู้ใช้ไม่ถูกต้องจะขึ้นแจ้งเตือน
                else
                {
                    cout << "\nInvalid Username, try again\n" << endl;
                    BlockInput(TRUE);
                    Sleep(2500);
                    BlockInput(FALSE);
                    system("cls");
                    cout << "=========== Login ===========\n"<< endl;
                }
            }
        }
        else
            cout << AccountFile << " : not accessible\nUnable to access user account database." << endl;
    }


    if (success)
    {
        cout << "\n" << setfill('=') << setw(31) << " \n";              // ถ้าชื่อผู้ใช้และรหัสผ่านถูกต้องจะขึ้นแจ้งเตือน
        BlockInput(TRUE);
        Sleep(500);
        system("color a");
        Sleep(1000);
        cout << "\nSystem :\nLogin Success, Welcome!\n" << setfill('=') << setw(31);
        Sleep(2500);
        system("cls");
        system("color f");
        resultReturn = true;
        BlockInput(FALSE);
    }
    else
    {
        cout << "\n" << setfill('=') << setw(31) << " \n";              // ถ้าพยายามเข้าสู่ระบบเกินจำนวนครั้งที่ตั้งไว้จะขึ้นแจ้งเดือน
        BlockInput(TRUE);
        Sleep(500);
        system("color c");
        Sleep(1000);
        cout << "\nWarning :\nYou have exceeded your login attempts.\n" << setfill('=') << setw(31);
        Sleep(2500);
        system("cls");
        resultReturn = false;
        BlockInput(FALSE);

        char warnNewAccount;
        do
        {
            system("color 6");
            cout << setfill('*') << setw(35) << " \n" << endl;              // ถ้าพยายามเข้าสู่ระบบเกินจำนวนครั้งที่ตั้งไว้จะมีเมนูให้เลือก
            cout << "Help :\nDo you want to create an account?\n\n\n";
            cout << "A) Create Account\nB) Back\n\n";
            cout << setfill('*') << setw(35) << " \n" << endl;
            cout << "Choose Menu : ";
            BlockInput(TRUE);
            cin >> warnNewAccount;
            BlockInput(FALSE);
            warnNewAccount = toupper(warnNewAccount);

            if (warnNewAccount=='A')            // ถ้ากด A จะสมัครบัญชีใหม่
            {
                system("color f");
                resultReturn = Register();
                break;
            }
            else if (warnNewAccount=='B')       // ถ้ากด B จะกลับหน้าหลัก
            {
                system("color f");
                system("cls");
                break;
            }
            else
            {
                cout << "\nInvalid menu, please try again.";
                BlockInput(TRUE);
                Sleep(2500);
                BlockInput(FALSE);
                system("cls");
            }
        } while (warnNewAccount!='B');
        
        if (warnNewAccount=='A')
            Login();
        else
            system("cls");
    }

    return resultReturn;
}


bool Register()             // สมัครบัญชีผู้ใช้
{
    int tryRegister=3;
    int count=0;
    string checkPass, newPass, newUser;
    bool resultReturn, duplicate=false ;


    do
    {
        system("cls");
        cout << "=========== Register ===========\n"<< endl;
        cout << "New Username : ";
        BlockInput(FALSE);
        cin >> newUser;             // ป้อนชื่อผู้ใช้ใหม่

        duplicate=false;
        string user, pass;

        ifstream InAccount(Path+AccountFile.c_str(), ios_base::in);
        if (InAccount.is_open())
        {
            while (!InAccount.eof())
            {   
                InAccount >> user >> pass;
                if (newUser==user)              // หากชื่อผู้ใช้ใหม่ตรงกับชื่อผู่ใช้ที่มีอยู่ในฐานข้อมูลแล้วจะไม่สามารถใช้ได้ และให้ตั้งชื่อใหม่
                {
                    cout << "\nThis username cannot be used.\n";
                    Sleep(1500);
                    duplicate = true;
                    break;
                }
            }
            InAccount.close();
        }
        else
            cout << AccountFile << " : not accessible\nUnable to access user account database." << endl;
    } while (duplicate==true);
    
    

    BlockInput(TRUE);
    cout << "New Password : ";          // ตั้งรหัสผ่าน
    BlockInput(FALSE);
    cin >> newPass;
    BlockInput(TRUE);
    cout << "Confirm Password : ";      // ใส่รหัสผ่านอีกครั้งเพื่อตรวจสอบ
    BlockInput(FALSE);
    cin >> checkPass;
    BlockInput(TRUE);
    count++;


    if (checkPass!=newPass)
    {   
        cout << "\nPassword is don't match, try again.";        // ถ้ารหัสผ่านไม่ตรงกันจะให้ป้อนรหัสอีกครั้ง
        BlockInput(TRUE);
        Sleep(2500);
        BlockInput(FALSE);
        system("cls");

        while (checkPass!=newPass && count<tryRegister)
        {
            system("cls");
            cout << "=========== Register ===========\n"<< endl;
            cout << "New Username : " << newUser << endl;
            cout << "New Password : " << newPass << endl;
            cout << "Confirm Password : ";
            BlockInput(FALSE);
            cin >> checkPass;
            BlockInput(TRUE);
            count++;

            if (count==tryRegister)
            {
                cout << "\nPassword is don't match\n\n";
                cout << setfill('=') << setw(33) << " " << endl;
            }

            if (checkPass!=newPass && count<tryRegister)
            {
                cout << "\nPassword is don't match, try again.\n";
            }

            BlockInput(TRUE);
            Sleep(2500);
            BlockInput(FALSE);
            system("cls");
        }  
    }

    if (count==tryRegister)                 // ถ้าป้อนรหัสผ่านไม่ตรงกันเกินจำนวนครั้งที่ตั้งไว้ การสร้างบัญชีจะไม่สำเร็จ
    {
        char warnRegister;
        
        do
        {
            system("color 6");
            cout << setfill('*') << setw(35) << " \n" << endl;      // มีเมนูให้เลือก
            cout << "Create account faill.\n\n";
            cout << "B) Back to Home\nQ) Exit\n\n";
            cout << setfill('*') << setw(35) << " \n" << endl;
            cout << "Choose menu : ";
            BlockInput(TRUE);
            cin >> warnRegister;
            BlockInput(FALSE);
            warnRegister = toupper(warnRegister);

            if (warnRegister=='B')          // ถ้ากด B จะกลับเมนูหลัก
            {
                system("cls");
                MainLogin();
            }
            else if (warnRegister=='Q')     // ถ้ากด Q จะออกจากโปรแกรม
            {
                resultReturn = false;
                break;
            }
            else
            {
                cout << "\n\nInvalid menu, try again.";
                system("cls");
                cout << setfill('=') << setw(33) << " " << endl;
            }
        } while ((warnRegister!='B')||(warnRegister!='Q'));
    }
    else
    {
        ofstream OutAccount(Path+AccountFile.c_str(), ios_base::out | ios_base::app);       // ถ้าสร้างบัญชีผู้ใช้ใหม่สำเร็จจะบันทึกชื่อผู้ใช้และรหัสผ่านลงในไฟล์เก็บข้อมูลบัญชีผู้ใช้
        if (OutAccount.is_open())
            OutAccount << left << setw(20) << newUser << "  " << newPass << endl;
        else
            cout << AccountFile << " : not accessible\nUnable to access user account database." << endl;
        OutAccount.close();

        cout << "\n" << setfill('=') << setw(33) << " " << endl;
        cout << "\nCreate account success.";
        BlockInput(TRUE);
        Sleep(3000);
        BlockInput(FALSE);
        system("cls");
        resultReturn = true;
    }

    return resultReturn;
}