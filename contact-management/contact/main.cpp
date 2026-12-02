#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<string>
#include<fstream>
#define MAX 1000
#define CONTACT_FILE "contacts.txt"
using namespace std;
void showmenu() {
	cout << "**********************" << endl;
	cout << "*****1、添加联系人*****" << endl;
	cout << "*****2、显示联系人*****" << endl;
	cout << "*****3、删除联系人*****" << endl;
	cout << "*****4、查找联系人*****" << endl;
	cout << "*****5、修改联系人*****" << endl;
	cout << "*****6、清空联系人*****" << endl;
	cout << "*****0、退出通讯录*****" << endl;
	cout << "**********************" << endl;
}
struct person {
	string m_name;
	int m_age;
	string m_sex;
	string m_phone;
	string m_addr;
};
struct addressbook {
	person personArray[MAX];
	int m_size;
};
void addperson(addressbook* abs) {
	if (abs->m_size == MAX) {
		cout << "通讯录已满，无法添加！" << endl;
		return;
	}
	else {
		//姓名
		string name;
		cout << "请输入姓名：" << endl;
		cin >> name;
		abs->personArray[abs->m_size].m_name = name;
		//性别
		cout << "请输入性别：" << endl;
		cout << "1 --- 男" << endl;
		cout << "2 --- 女" << endl;
		int sex = 0;
		while (true) {
			cin >> sex;
			if (sex == 1) {
				abs->personArray[abs->m_size].m_sex = "男";
				break;
			}
			else if (sex == 2) {
				abs->personArray[abs->m_size].m_sex = "女";
				break;
			}
			else {
				cout << "输入有误，请重新输入！" << endl;
			}
		}
		//年龄
		int age = 0;
		cout << "请输入年龄：" << endl;
		cin >> age;
		abs->personArray[abs->m_size].m_age = age;
		//电话
		string phone;
		cout << "请输入电话：" << endl;
		cin >> phone;
		abs->personArray[abs->m_size].m_phone = phone;
		//地址
		string addr;
		cout << "请输入地址：" << endl;
		cin >> addr;
		abs->personArray[abs->m_size].m_addr = addr;
		abs->m_size++;
		cout << "添加成功！" << endl;
		system("pause");//按任意键继续
		system("cls");//清屏
	}
}
void showperson(addressbook* abs) {
	if (abs->m_size == 0) {
		cout << "通讯录为空！" << endl;
		return;
	}
	else {
		for (int i = 0; i < abs->m_size; i++) {
			cout << "姓名：" << abs->personArray[i].m_name << "\t";
			cout << "性别：" << abs->personArray[i].m_sex << "\t";
			cout << "年龄：" << abs->personArray[i].m_age << "\t";
			cout << "电话：" << abs->personArray[i].m_phone << "\t";
			cout << "地址：" << abs->personArray[i].m_addr << endl;
		}
	}
	system("pause");//按任意键继续
	system("cls");//清屏
}
int isexist(addressbook* abs, string name) {
	for (int i = 0; i < abs->m_size; i++) {
		if (abs->personArray[i].m_name == name) {
			return i;
		}
	}
	return -1;
}
void deleteperson(addressbook* abs) {
	cout << "请输入您要删除的联系人" << endl;
	string name;
	cin >> name;
	int ret = isexist(abs, name);
	if (ret != -1) {
		for (int i = ret;i < abs->m_size;i++) {
			abs->personArray[i] = abs->personArray[i + 1];
		}
		abs->m_size--;
		cout << "删除成功" << endl;
	}
	else {
		cout << "查无此人";
	}
	system("pause");
	system("cls");
}
void findperson(addressbook* abs) {
	cout << "请输入想查找的联系人" << endl;
	string name;
	cin >> name;
	int ret = isexist(abs, name);
	if (ret != -1) {
		cout << "姓名：" << abs->personArray[ret].m_name << "\t";
		cout << "性别：" << abs->personArray[ret].m_sex << "\t";
		cout << "年龄：" << abs->personArray[ret].m_age << "\t";
		cout << "电话：" << abs->personArray[ret].m_phone << "\t";
		cout << "地址：" << abs->personArray[ret].m_addr << endl;
	}
	else {
		cout << "查无此人" << endl;
	}
	system("pause");
	system("cls");
}
void modifyperson(addressbook* abs) {
	cout << "请输入您要修改的联系人" << endl;
	string name;
	cin >> name;
	int ret = isexist(abs, name);
	if (ret != -1) {
		cout << "请输入新的姓名：" << endl;
		cin >> abs->personArray[ret].m_name;
		cout << "请输入新的性别：" << endl;
		cout << "1 --- 男" << endl;
		cout << "2 --- 女" << endl;
		int sex;
		while (true) {
			cin >> sex;
			if (sex == 1) {
				abs->personArray[ret].m_sex = "男";
				break;
			}
			else if (sex == 2) {
				abs->personArray[ret].m_sex = "女";
				break;
			}
			else {
				cout << "输入有误，请重新输入！" << endl;
			}
		}
		cout << "请输入新的年龄：" << endl;
		cin >> abs->personArray[ret].m_age;
		cout << "请输入新的电话：" << endl;
		cin >> abs->personArray[ret].m_phone;
		cout << "请输入新的地址：" << endl;
		cin >> abs->personArray[ret].m_addr;
		cout << "修改成功！" << endl;
	}
	else {
		cout << "查无此人" << endl;
	}
	system("pause");
	system("cls");
}
void cleanperson(addressbook* abs) {
	abs->m_size = 0;
	cout << "通讯录已清空！" << endl;
	system("pause");
	system("cls");
}
// ---------- 文件存档：退出时写回，启动时读回 ----------
//把当前通讯录写进文件，覆盖上一次的内容
void savecontacts(addressbook* abs) {
	ofstream fout(CONTACT_FILE);
	if (!fout) {
		cout << "存档失败：无法写入 " << CONTACT_FILE << endl;
		return;
	}
	for (int i = 0; i < abs->m_size; i++) {
		fout << abs->personArray[i].m_name << " "
			<< abs->personArray[i].m_sex << " "
			<< abs->personArray[i].m_age << " "
			<< abs->personArray[i].m_phone << " "
			<< abs->personArray[i].m_addr << endl;
	}
	fout.close();
	cout << "已保存 " << abs->m_size << " 条联系人到 " << CONTACT_FILE << endl;
}
//从文件读回联系人。文件不存在说明是第一次运行，通讯录保持为空
void loadcontacts(addressbook* abs) {
	ifstream fin(CONTACT_FILE);
	if (!fin) {
		return;
	}
	string name, sex, phone, addr;
	int age = 0;
	//一行一个联系人，五个字段用空格隔开，读到文件末尾或通讯录存满为止
	while (abs->m_size < MAX && fin >> name >> sex >> age >> phone >> addr) {
		int i = abs->m_size;
		abs->personArray[i].m_name = name;
		abs->personArray[i].m_sex = sex;
		abs->personArray[i].m_age = age;
		abs->personArray[i].m_phone = phone;
		abs->personArray[i].m_addr = addr;
		abs->m_size++;
	}
	fin.close();
	if (abs->m_size > 0) {
		cout << "已从 " << CONTACT_FILE << " 读入 " << abs->m_size << " 条联系人" << endl;
	}
}
int main() {
	//创建通讯录结构体变量
	addressbook abs;
	abs.m_size = 0;
	loadcontacts(&abs);//启动时读回上次保存的联系人
	int select = 0;//定义一个变量用于接收用户的选择
	do {
		//菜单函数
		showmenu();
		cin >> select;
		switch (select) {
		case 1:
			// 添加联系人逻辑
			addperson(&abs);//地址传递
			break;
		case 2:
			// 显示联系人逻辑
			showperson(&abs);//地址传递
			break;
		case 3:
		{			
			// 删除联系人逻辑
			deleteperson(&abs);
			//地址传递
			break;
		}
		case 4:
			// 查找联系人逻辑
			findperson(&abs);
			break;
		case 5:
			// 修改联系人逻辑
			modifyperson(&abs);
			break;
		case 6:
			// 清空联系人逻辑
			//只需将通讯录的大小置为0即可，下次添加直接覆盖
			cleanperson(&abs);
			break;
		case 0:
			// 退出通讯录逻辑
			cout << "退出通讯录，欢迎下次使用！" << endl;
			break;
		default:
			cout << "无效选择，请重新输入！" << endl;
		}
	} while (select);
	savecontacts(&abs);//退出前把通讯录写回文件
	return 0;

}