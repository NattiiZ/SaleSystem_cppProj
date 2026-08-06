#ifndef GLOBALS_H
#define GLOBALS_H

#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <time.h>
#include <windows.h>

using namespace std;

// ##################### CONFIG #####################   ตั้งค่าตัวแปร ชื่อไฟล์ และโฟลเดอร์ต่างๆได้

extern string FolderName;          // ชื่อโฟลเดอร์หลัก
extern string CustomerFolder;      // ชื่อโฟลเดอร์เก็บข้อมูลและการสั่งซื้อสินค้าของลูกค้า
extern string DailyFolder;         // ชื่อโฟลเดอร์เก็บข้อมูลการสั่งซื้อแต่ละวัน

extern const string AccountFile;   // ไฟล์เก็บข้อมูลและการสั่งซื้อสินค้าของลูกค้า
extern const string StockFile;     // ไฟล์เก็บข้อมูลสินค้า
extern const string DailyLog;      // ไฟล์เก็บข้อมูลวันที่มีการซื้อสินค้า
extern const string ID_File;       // ไฟล์เก็บรหัสลูกค้าและจำนวนออเดอร์

extern const string Path;          // ใช้สำหรับการเข้าโฟลเดอร์หลัก
extern const string CustomerPath;  // ใช้สำหรับการเข้าโฟลเดอร์เก็บข้อมูลการสั่งซื้อแต่ละวัน
extern const string DailyPath;     // ใช้สำหรับการเข้าโฟลเดอร์เก็บข้อมูลการสั่งซื้อแต่ละวัน

extern float vat;                  // ภาษีมูลค่าเพิ่ม หน่วยเปอร์เซ็นต์

extern string CategoryList[];      // ชื่อหมวดหมู่สินค้า
extern string ProductAdd[][4];     // ชื่อสินค้า
extern float PriceAdd[][4];        // ราคาสินค้า

#endif
