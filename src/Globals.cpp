#include "Globals.h"

string FolderName = "Database";                     // ชื่อโฟลเดอร์หลัก
string CustomerFolder = "Customer";                 // ชื่อโฟลเดอร์เก็บข้อมูลและการสั่งซื้อสินค้าของลูกค้า
string DailyFolder = "DailyOrders";                 // ชื่อโฟลเดอร์เก็บข้อมูลการสั่งซื้อแต่ละวัน

const string AccountFile = "Account.dat";           // ไฟล์เก็บข้อมูลและการสั่งซื้อสินค้าของลูกค้า
const string StockFile = "Stock.dat";               // ไฟล์เก็บข้อมูลสินค้า
const string DailyLog = "Daily.dat";                // ไฟล์เก็บข้อมูลวันที่มีการซื้อสินค้า
const string ID_File = "LastID.dat";                // ไฟล์เก็บรหัสลูกค้าและจำนวนออเดอร์

const string Path = FolderName+"/";                 // ใช้สำหรับการเข้าโฟลเดอร์หลัก
const string CustomerPath = CustomerFolder+"/";     // ใช้สำหรับการเข้าโฟลเดอร์เก็บข้อมูลการสั่งซื้อแต่ละวัน
const string DailyPath = DailyFolder+"/";           // ใช้สำหรับการเข้าโฟลเดอร์เก็บข้อมูลการสั่งซื้อแต่ละวัน

float vat = 3.0;        // ภาษีมูลค่าเพิ่ม หน่วยเปอร์เซ็นต์

string CategoryList[]  = {"Shirt Category", "Pants Category", "Shoes Category"};                        // ชื่อหมวดหมู่สินค้า
string ProductAdd[][4] = {  {"T-Shirt", "Shirt", "Jacket", "Suit"},                                     // ชื่อสินค้า
                            {"Shorts", "Trousers", "Jeans", "Skirt"},                                  
                            {"Sneaker", "Sandals", "High-heels", "Boots"}};                             
float PriceAdd[][4]    = {{100, 150, 200, 1000}, {100, 175, 625, 150}, {350, 125, 325, 125}};           // ราคาสินค้า
