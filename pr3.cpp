#include <iostream>

int index = 0;

union info
{
    char address[255];
    int departmentNumber;
};
struct Phone
{
public: static Phone list[100];

    int type;
    long long phoneNumber;
    char name[255];
    info info;

public:
    static void NewOfficialPhone()
    {
        Phone phone;
        phone.type = 1;
        do
        {
            std::cout << "phoneNumber: ";
            std::cin >> phone.phoneNumber;

        } while (phone.phoneNumber > 99999999999 || phone.phoneNumber < 10000000000);
        std::cin.ignore();
        std::cout << "name: ";
        std::cin.getline(phone.name, 255);
        std::cout << "department number: ";
        std::cin >> phone.info.departmentNumber;
        phone.list[index] = phone;
        index++;
    }
    static void NewPersonalPhone()
    {
        Phone phone;
        phone.type = 2;
        do
        {
            std::cout << "phoneNumber: ";
            std::cin >> phone.phoneNumber;

        } while (phone.phoneNumber > 99999999999 || phone.phoneNumber < 10000000000);
        std::cin.ignore();
        std::cout << "name: ";
        std::cin.getline(phone.name, 255);
        std::cout << "address: ";
        std::cin.getline(phone.info.address, 255);
        phone.list[index] = phone;
        index++;
    }
    static void FindContactsWithSameName(char name[255])
    {
        Sort();
        std::cout << "Contacts with name " << name << ":\n---------------------------\n";
        if (index == 0)
        {
            std::cout << "none\n";
        }
        for (int i = 0; i < index; i++)
        {
            if (strcmp(list[i].name, name) == 0)
            {
                list[i].PrintInfo();
            }
        }
    }
    static void Sort()
    {
        Phone temp;
        for (int i = 0; i < index; i++)
        {
            for (int j = 0; j < index - i - 1; j++)
            {
                if (strcmp(list[j].info.address, list[j + 1].info.address) > 0)
                {
                    if (list[j].type == list[j + 1].type && list[j].type == 1)
                    {
                        temp.type = list[j].type;
                        strcpy_s(temp.name, list[j].name);
                        temp.phoneNumber = list[j].phoneNumber;
                        strcpy_s(temp.info.address, list[j].info.address);

                        list[j] = list[j + 1];

                        list[j + 1] = temp;
                    }
                    else
                    {
                        temp.type = list[j+1].type;
                        strcpy_s(temp.name, list[j+1].name);
                        temp.phoneNumber = list[j+1].phoneNumber;
                        temp.info = list[j+1].info;

                        list[j+1] = list[j];

                        list[j] = temp;
                    }
                }
            }
        }
    }
    void PrintInfo()
    {
        if (type == 1)
        {
            std::cout << "Official phone\n" << "name: " << name << "\nphone number: " << phoneNumber << "\ndepartment number: " << info.departmentNumber << "\n---------------------------\n";
        }
        else if (type == 2)
        {
            std::cout << "Personal phone\n" << "name: " << name << "\nphone number: " << phoneNumber << "\naddress: " << info.address << "\n---------------------------\n";
        }
    }
};
Phone Phone::list[];
int main()
{
    int selection;
    do
    {
        std::cout << "1 - Show list\n2 - Official phone\n3 - Personal phone\n4 - Find contacts with same name\nChoose: ";
        std::cin >> selection;
        switch (selection)
        {
            case 1:
            {
                for (int i = 0; i < index; i++)
                {
                    Phone::list[i].PrintInfo();
                }
                break;
            }
            case 2:
            {
                Phone::NewOfficialPhone();
                break;
            }
            case 3:
            {
                Phone::NewPersonalPhone();
                break;
            }
            case 4:
            {
                std::cin.ignore();
                std::cout << "name: ";
                char name[255];
                std::cin.getline(name, 255);
                Phone::FindContactsWithSameName(name);
                break;
            }
        }

    } while (true);
}
