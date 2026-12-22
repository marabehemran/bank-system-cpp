
#pragma once
#include "clsUtil.h"
#include <iostream>
#include <string>
#include "clsPerson.h"
#include "clsString.h"
#include <vector>
#include <fstream>
#include <iomanip>
#include "clsInputValidate.h"
using namespace std;

class clsBankClient : public clsPerson
{
private:

    enum enMode { EmptyMode = 0, UpdateMode = 1 ,AddNewMode=2};
    enMode _Mode;


  
    string _AccountNumber;
    string _PinCode;
    float _AccountBalance;
    bool _MarkForDelete = false;

    static void ReadClientInfo(clsBankClient& Client) {
        cout << "enter firstname: ";
        Client.FirstName = clsInputValidate::ReadString();
        cout << "enter lastName: ";
        Client.LastName = clsInputValidate::ReadString();
        cout << "enter email: ";
        Client.Email = clsInputValidate::ReadString();
        cout << "enter phone: ";
        Client.Phone = clsInputValidate::ReadString();
        cout << "enter PinCode: ";
        Client.PinCode = clsInputValidate::ReadString();
        cout << "enter Account Balance: ";
        Client.AccountBalance = clsInputValidate::ReadFloatNumber();
    }

    static  vector <clsBankClient> _LoadClientsDataFromFile()
    {

        vector <clsBankClient> vClients;

        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {

            string Line;


            while (getline(MyFile, Line))
            {

                clsBankClient Client = _ConvertLinetoClientObject(Line);

                vClients.push_back(Client);
            }

            MyFile.close();

        }

        return vClients;

    }


    static void _SaveCleintsDataToFile(vector <clsBankClient> vClients)
    {

        fstream MyFile;
        MyFile.open("Clients.txt", ios::out);//overwrite

        string DataLine;

        if (MyFile.is_open())
        {

            for (clsBankClient C : vClients)
            {
                if (C._MarkForDelete == false) {
                    DataLine = _ConverClientObjectToLine(C);
                    MyFile << DataLine << endl;

                }
               
            }

            MyFile.close();

        }

    }
    void _AddDataLineToFile(string stDataLine) {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::out|ios::app);//overwrite
        if (MyFile.is_open()) {
            MyFile << stDataLine << endl;
            MyFile.close();
        }
    }
    void _Update()
    {
        vector < clsBankClient> _vClients;
        _vClients = _LoadClientsDataFromFile();
        for (clsBankClient& C : _vClients) {
            if (C.AccountNumber() == AccountNumber()) {
                C = *this;
                break;
            }
        }
        _SaveCleintsDataToFile(_vClients);

    }
    void _AddNew() {
        _AddDataLineToFile(_ConverClientObjectToLine(*this));
    }
   
    static clsBankClient _ConvertLinetoClientObject(string Line, string Seperator = "#//#") {
        vector<string> vClientData = clsString::Split(Line, Seperator);

        // تحقق من أن عدد العناصر 7
        if (vClientData.size() != 7) {
            cout << "تحذير: السطر التالي غير صالح:\n" << Line << endl;
            return _GetEmptyClientObject();
        }

        return clsBankClient(enMode::UpdateMode,
            vClientData[0], vClientData[1], vClientData[2],
            vClientData[3], vClientData[4], vClientData[5],
            stod(vClientData[6]));
    }

    static string _ConverClientObjectToLine(clsBankClient Client, string Seperator = "#//#")
    {

        string stClientRecord = "";
        stClientRecord += Client.FirstName + Seperator;
        stClientRecord += Client.LastName + Seperator;
        stClientRecord += Client.Email + Seperator;
        stClientRecord += Client.Phone + Seperator;
        stClientRecord += Client.AccountNumber() + Seperator;
        stClientRecord += Client.PinCode + Seperator;
        stClientRecord += to_string(Client.AccountBalance);

        return stClientRecord;

    }

    static clsBankClient _GetEmptyClientObject()
    {
        return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }
   
    

    static float GetTotalBalance()
    {
        vector <clsBankClient> vClients = clsBankClient::GetClientsList();

        double TotalBalances = 0;

        for (clsBankClient Client : vClients)
        {

            TotalBalances += Client.AccountBalance;
        }

        return TotalBalances;

    }
   
    //
public:
    bool Delete() {
        vector < clsBankClient> _vClients;
        _vClients = _LoadClientsDataFromFile();
        for (clsBankClient& C : _vClients) {

            if (C.AccountNumber() == _AccountNumber) {
                C._MarkForDelete = true;
                break;
            }
        }
        _SaveCleintsDataToFile(_vClients);
        *this = _GetEmptyClientObject();
        return true;

    }
    static clsBankClient GetAddNewClientObject(string AccountNumber) {
        return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
    }
    enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, svFaildAccountNumberExists = 2 };
    enSaveResults Save() {
        switch (_Mode) {
        case enMode::EmptyMode:
            return enSaveResults::svFaildEmptyObject;
        case enMode::UpdateMode:
            _Update();
            return enSaveResults::svSucceeded;
        case enMode::AddNewMode:
            if (clsBankClient::IsClientExist(_AccountNumber)) {
                return enSaveResults::svFaildAccountNumberExists;
            }
            else {
                _AddNew();
                _Mode = enMode::UpdateMode;
                return enSaveResults::svSucceeded;
            }

        }


    }

    clsBankClient(enMode Mode, string FirstName, string LastName,
        string Email, string Phone, string AccountNumber, string PinCode,
        float AccountBalance) :
        clsPerson(FirstName, LastName, Email, Phone)

    {
        _Mode = Mode;
        _AccountNumber = AccountNumber;
        _PinCode = PinCode;
        _AccountBalance = AccountBalance;

    }

    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }


    string AccountNumber()
    {
        return _AccountNumber;
    }

    void SetPinCode(string PinCode)
    {
        _PinCode = PinCode;
    }

    string GetPinCode()
    {
        return _PinCode;
    }
    __declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;

    void SetAccountBalance(float AccountBalance)
    {
        _AccountBalance = AccountBalance;
    }

    float GetAccountBalance()
    {
        return _AccountBalance;
    }
    __declspec(property(get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;

    void Print()
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << FirstName;
        cout << "\nLastName    : " << LastName;
        cout << "\nFull Name   : " << FullName();
        cout << "\nEmail       : " << Email;
        cout << "\nPhone       : " << Phone;
        cout << "\nAcc. Number : " << _AccountNumber;
        cout << "\nPassword    : " << _PinCode;
        cout << "\nBalance     : " << _AccountBalance;
        cout << "\n___________________\n";

    }


    static clsBankClient Find(string AccountNumber)
    {


        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLinetoClientObject(Line);
                if (Client.AccountNumber() == AccountNumber)
                {
                    MyFile.close();
                    return Client;
                }

            }

            MyFile.close();

        }

        return _GetEmptyClientObject();
    }

    static clsBankClient Find(string AccountNumber, string PinCode)
    {



        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLinetoClientObject(Line);
                if (Client.AccountNumber() == AccountNumber && Client.PinCode == PinCode)
                {
                    MyFile.close();
                    return Client;
                }

            }

            MyFile.close();

        }
        return _GetEmptyClientObject();
    }


    static bool IsClientExist(string AccountNumber)
    {

        clsBankClient Client1 = clsBankClient::Find(AccountNumber);
        return (!Client1.IsEmpty());
    }
    static void UpdateClient() {
        string AccountNumber = "";
        cout << "pleace enter Client Acount Number: ";
        AccountNumber = clsInputValidate::ReadString();
        while (!IsClientExist(AccountNumber)) {
            cout << "pleace enter Client Acount Number: ";
            AccountNumber = clsInputValidate::ReadString();
        }
        clsBankClient Client = clsBankClient::Find(AccountNumber);
        Client.Print();

        cout << "\n\nUpdate Client Info: ";
        cout << "\n--------------------------\n";


        clsBankClient::ReadClientInfo(Client);

        enSaveResults SaveResults = Client.Save();;
        switch (SaveResults) {
        case enSaveResults::svSucceeded:
            cout << "\n Account Update Seccessfully :-)\n";
            Client.Print();
            break;
        case  enSaveResults::svFaildEmptyObject:
            cout << "\n Eroor account was not saved because it's Empty\n";
        }

    }
    static void AddNewClient() {
        string AccountNumber = "";
        cout << "pleace Enter Account Number: ";
        AccountNumber = clsInputValidate::ReadString();
        while (IsClientExist(AccountNumber)) {
            cout << "Account Number is already used,Choose anuther one: ";
            AccountNumber = clsInputValidate::ReadString();
        }
        clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccountNumber);
        ReadClientInfo(NewClient);
        enSaveResults SaveResult;
        SaveResult = NewClient.Save();
        
        switch (SaveResult)
        {
        case enSaveResults::svSucceeded:
            cout << "\nAccount Addeded Successfully :-)\n";
            NewClient.Print();
            break;
        case enSaveResults::svFaildEmptyObject:
            cout << "\n Eroor account was not saved because it's Empty\n";
            break;
        case enSaveResults::svFaildAccountNumberExists:
            cout << "\nError: Account number already exists!\n";
            break;
        }
    
    }
   static void DeleteClient() {
       string AccountNumber = "";
       cout << "pleace enter Account Number: ";
       AccountNumber = clsInputValidate::ReadString();
       while (!IsClientExist(AccountNumber)) {
           cout << "Account Number is not found,chose anuther one: ";
           AccountNumber = clsInputValidate::ReadString();
       }
       clsBankClient Client = clsBankClient::Find(AccountNumber);
       Client.Print();

       cout << "\n Are you sure you want to delete this client y/n? ";
       char Ansure = 'n';
       cin >> Ansure;
       if (Ansure == 'Y' || Ansure == 'y') {
           if (Client.Delete()) {
               cout << "\nClient Deleted Successfully :-)\n";
               Client.Print();
           }
           else {
               cout << "\nError Client was not Deleted\n";
           }
               
       }
    }

   static vector<clsBankClient> GetClientsList() {
       return _LoadClientsDataFromFile();
   }
   static void showsClientList()
   {
       vector<clsBankClient> vClientsData = clsBankClient::GetClientsList();

       cout << "\t\t\t\t\t\tClient list (" << vClientsData.size() << ") Clients(S).\t\t\t\t\n";
       cout << "------------------------------------------------------------------------------------------------------------------------\n";
       cout << '|' << setw(16) << left << "Account Number" <<
           '|' << setw(30) << left << "Client name" <<
           '|' << setw(14) << left << "Phone" <<
           '|' << setw(30) << left << "Email" <<
           '|' << setw(10) << left << "Pin code" <<
           '|' << setw(10) << left << "Balance";
       cout << '\n';
       cout << "------------------------------------------------------------------------------------------------------------------------\n";
       for (clsBankClient& i : vClientsData)
       {
           cout << '|' << setw(16) << left << i.AccountNumber() <<
               '|' << setw(30) << left << i.FullName() <<
               '|' << setw(14) << left << i.Phone <<
               '|' << setw(30) << left << i.Email <<
               '|' << setw(10) << left << i.PinCode <<
               '|' << setw(10) << left << i.AccountBalance;
           cout << '\n';
       }
       cout << "------------------------------------------------------------------------------------------------------------------------\n";
   }



   static void ShowTotalBalances()
   {
       vector<clsBankClient> vClientsData = clsBankClient::GetClientsList();

       cout << "\t\t\t\t\t\tClient list (" << vClientsData.size() << ") Clients(S).\t\t\t\t\n";
       cout << "--------------------------------------------------------------------------------------------------------\n";
       cout << '|' << setw(16) << left << "Account Number" <<
           '|' << setw(30) << left << "Client name" <<
           '|' << setw(10) << left << "Balance";
       cout << '\n';
       cout << "---------------------------------------------------------------------------------------------------------\n";

       for (clsBankClient& i : vClientsData)
       {
           cout << '|' << setw(16) << left << i.AccountNumber() <<
               '|' << setw(30) << left << i.FullName() <<
               '|' << setw(10) << left << i.AccountBalance;
           cout << '\n';
       }
       cout << "---------------------------------------------------------------------------------------------------------\n";

       float TotalBalances = clsBankClient::GetTotalBalance();
       cout << "\t\t\t\t\t\tTotal Balances = " << TotalBalances << '\n';
       cout << "\t\t\t\t\t\tTotal Balances = " << clsUtil::NumberToText(TotalBalances) << '\n';


   }

   void Deposit(double Amount)
   {
       _AccountBalance += Amount;
       Save();
   }


   bool Withdraw(double Amount)
   {
       if (Amount > _AccountBalance)
       {
           return false;
       }
       else
       {
           _AccountBalance -= Amount;
           Save();
           return true;
       }

   }



   static double GetTotalBalances()
   {
       vector <clsBankClient> vClients = clsBankClient::GetClientsList();

       double TotalBalances = 0;

       for (clsBankClient Client : vClients)
       {

           TotalBalances += Client.AccountBalance;
       }

       return TotalBalances;
   }

};
