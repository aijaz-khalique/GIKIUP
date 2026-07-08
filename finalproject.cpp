#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>
#include <windows.h>
using namespace std;




void delay(int milliseconds) {
    Sleep(milliseconds);  // Windows-specific
}

void signup();
bool login();


int place(int &count,int &i,int quant,int price[],int quantity[],string food[]);
int cart(int i,int count,int price[],int quantity[],string food[]);
void editcart(int &count, int price[], int quantity[], string food[]);
void emptycart();
void checkout(int bill);


int main() {
    int choice;
    char opt;
    cout << R"(
                                  _____ _  _  __ _  _     ____                             
                                /  __// \/ |/ // \/ \ /\/  __\                            
      _____ _____ _____ _____   | |  _| ||   / | || | |||  \/|  _____ _____ _____ _____   
      \____\\____\\____\\____\  | |_//| ||   \ | || \_/||  __/  \____\\____\\____\\____\  
                                \____\\_/\_|\_\\_/\____/\_/                                                                                                                                      
        )" << "\033[0m\n";

    cout << "\n ============ ========== ============ \n";
    cout << " 1. Sign Up \n";
    cout << " 2. Login \n";
    cout << " 3. Exit \n";
    cout << "Enter Your choice : ";
    cin >> choice;

    if(choice == 1) {
        signup();
        delay(1000);
        system("cls");
        cout << "\nNow please login to continue...\n";
        if(!login()) return 0;
    }
    else if(choice == 2) {
        if(!login())
        {
            cout<<endl;
            cout<<"Do you want to signup (y/n): ";
            cin>>opt;
            if(opt == 'y' || opt == 'Y')
            {
                delay(1000);
                system("cls");
                cout<<"Now please signup : "<<endl;
                signup();
            }
            else
            {
                cout<<"Exiting program !! "<<endl;
                return 0;
            }

        }

    }
    else if(choice == 3) {
        cout << " Thank you for using Food App\n";
        return 0;
    }
    else {
        cout << " Enter a valid choice!\n";
        return 0;
    }
    delay(2000);
    system("cls");

  
    int order,count=0,i=0,quant;                                 //main 
    char again;
    int price[25],quantity[25];
    string food[25];
    cout << "\n------Welcome to Gikiup------\n";

    do {
        if(i>24){
            cout<<"Cart is full!";
            break;
        }
        cout << "[1] Place Order\n[2] Exit\nChoose: ";
        cin >> order;

        switch(order) {
            case 1:
                place(count, i, quant, price, quantity, food);
                break;
            case 2:
                cout << "Thank you!\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }

        if (order != 2) {
            cout << "Do you want to continue? (y/n): ";
            cin >> again;
        } else {
            break;
        }

    } while(again == 'y' || again == 'Y');

    delay(1000);
    system("cls"); 
   if(count == 0) {
    char ch;
    cout<<endl<<" Your cart is empty !!! "<<endl;
    cout<<"Do you want to order again? (y/n): ";
    cin>>ch;

    if(ch == 'y' || ch == 'Y') {
        system("cls");
        main();   // restart ordering
    } else {
        cout << "Thank you for using Food App!\n";
        return 0;
    }
}
else {
    cout<<"------Your Order------\n";
    cart(count,count,price,quantity,food);

    int totalFoodBill = 0;
    for(int j=0;j<count;j++){
        totalFoodBill += price[j] * quantity[j];
    }
    checkout(totalFoodBill);
}

    return 0;
}


void signup() {
    ofstream file("user.txt", ios :: app);                               //sign up
    string email , password ;
    cout<<endl<<"--------- SIGN UP ---------"<<endl;
    cout<<"Enter your Email : ";
    cin>>email;
    cout<<"Set your password : ";
    cin>>password;
    file<<email<<" "<<password<<endl;
    file.close();
    cout<<endl<<" Account created successfully  ";
}


bool login() {
    ifstream file("user.txt");
    string storedmail , storedpassword , email , password ;     //login system
    int attempts = 3;
    while(attempts > 0) {
        cout<<endl<<"----------- LOGIN -----------"<<endl;
        cout<<"Enter your Email to login : ";
        cin>>email;
        cout<<"Enter your password : ";
        cin>>password;

        file.clear();
        file.seekg(0);

        while(file >> storedmail >> storedpassword ) {
            if( email == storedmail && password == storedpassword ) {
                cout<<endl<<" Login successful\n";
                file.close();
                return true;
            }
        }
        attempts-- ;
        cout<<" Wrong Email or password !!!";
        cout<<" Attempts left : "<<attempts<<endl;
    }
    file.close();
    cout<<" Access denied  ";
    return false;
}
int place(int &count,int &i,int quant,int price[],int quantity[],string food[]) {         //main function /menu 
    int choice;
    char again;
    do {
        cout << "Select Restaurant \n";
        cout << "[1] Hot and Spicy\n[2] AYAN GARDEN\n[3] RAJU\n[4]View Your Cart\n[5]Edit your cart\nChoose: ";
        cin >> choice;
        switch(choice) {		
            case 1:
                cout << "------Menu of Hot and Spicy------\n[1] Pizza\n[2] Burger\n[3] Starters\n[4]View Your Cart\n[5]Edit your Cart\nChoose: ";
                cin >> choice;
                switch(choice) {
                    case 1:
                        cout << "Which pizza you want to order?\n[1] Tandoori pizza RS.300\n[2] Fajita pizza RS.400\n[3] BBQ pizza RS.500\n[4]View Your Cart\n[5]Edit your cart\nChoose: ";
                        cin >> choice;
                        switch(choice) {
                            case 1:{
								cout << "Price: RS.300\nquantity: "; 
								cin>>quant;
								quantity[i]=quant;
								food[i]="Tandoori pizza";
								price[i]=300;
								i++;
								count++;
								break;}
                            case 2:{
								cout << "Price: RS.400\nquantity: "; 
								cin>>quant;
								quantity[i]=quant;
								food[i]="Fajita pizza";
								price[i]=400;
								i++;
								count++;
								break;}
                            case 3:{
								cout << "Price: RS.500\nquantity: "; 
								cin>>quant;
								quantity[i]=quant;
								food[i]="BBQ pizza";
								price[i]=500;
								i++;
								count++;
								break;}
                            case 4:
                                cout<<"------Yiew your Cart------\n";
                                cart(i,count,price,quantity,food);
                                break;
                            case 5:
                                cout <<"------Edit your Cart------\n";
                                editcart(count,price,quantity,food);
                                break;    
                            default: cout << "Invalid choice!\n"; break;
                        }
                        break;
                    case 2:
                        cout << "Which burger you want to order?\n[1] Tower burger RS.300\n[2] Fillet burger RS.400\n[3] Zinger+Fillet burger RS.500\n[4]View Your Cart\n[5]Edit you Cart\nChoose: ";
                        cin >> choice;
                        switch(choice) {
                            case 1:{ 
                                cout << "Price: RS.300\nquantity: "; 
                                cin>>quant;
								quantity[i]=quant;
								food[i]="Tower burger";
								price[i]=300;
								i++;
								count++;
                                break;}
                            case 2:{
                                cout << "Price: RS.400\nquantity: "; 
                                cin>>quant;
								quantity[i]=quant;
								food[i]="Fillet burger";
								price[i]=400;
								i++;
								count++;
                                break;}
                            case 3:{
                                cout << "Price: RS.500\nquantity: ";
                                cin>>quant;
								quantity[i]=quant;
								food[i]="Zinger+Fillet";
								price[i]=500;
								i++;
								count++;
                                break;}
                            case 4:
                                cout<<"------Yiew your Cart------\n";
                                cart(i,count,price,quantity,food);
                                break;
                            case 5:
                                cout <<"------Edit your Cart-------\n";
                                editcart(count,price,quantity,food);
                                break;       
                            default: cout << "Invalid choice!\n"; break;
                        }
                        break;
                    case 3:
                        cout << "Which starter you want to order?\n[1] Fired wings RS.300\n[2] Nuggets wings RS.400\n[3] Crispy chicken RS.500\n[4]View Your Cart\n[5]Edit your Cart\nChoose: ";
                        cin >> choice;
                        switch(choice) {
                            case 1:{
                                cout << "Price: RS.300\nquantity: ";
                                cin>>quant;
								quantity[i]=quant;
								food[i]="Fired wings";
								price[i]=300;
								i++;
								count++;
                                break;}
                            case 2:{
                                cout << "Price: RS.400\nquantity: "; 
                                cin>>quant;
								quantity[i]=quant;
								food[i]="Nuggets wings";
								price[i]=400;
								i++;
								count++;
                                break;}
                            case 3:{
                                cout << "Price: RS.500\nquantity: "; 
                                cin>>quant;
								quantity[i]=quant;
								food[i]="Crispy chicken";
								price[i]=500;
								i++;
								count++;
                                break;}
                            case 4:
                                cout<<"------Yiew your Cart------\n";
                                cart(i,count,price,quantity,food);
                                break;
                            case 5:
                                cout <<"------Edit your Cart------\n";
                                editcart(count,price,quantity,food);
                                break;       
                            default: cout << "Invalid choice!\n"; break;
                        }
                    
                        break;
                    case 4:
                        cout<<"------Yiew your Cart------\n";
                        cart(i,count,price,quantity,food);
                        break;
                    case 5:
                        cout<<"------Edit your Cart------\n";
                        editcart(count,price,quantity,food);
                        break;
                    default:
                        cout << "Invalid choice!\n"; break;
                }
                break;

            case 2:
            case 3:
                cout << "------Menu------\n";
                cout << "[1] Breakfast (no breakfast after 11:30 AM)\n[2] Lunch/Dinner\n[3]View Your Cart\n[4]Edit your cart\nChoose: ";
                cin >> choice;

                switch(choice) {
                    case 1:
                        cout << "[1] Eggs\n[2] Paratha\n[3]View Your chart\n[4]Edit your cart\nChoose: ";
                        cin >> choice;
                        switch(choice) {
                            case 1:
                                 cout << "[1] Omelete RS.100\n[2] Cheese Omelete RS.150\n[3] Half-fry egg RS.100\n[4] Full-fry egg RS.200\n[5]View Your Cart\n[6]Edit your Cart\nChoose: ";
                                cin >> choice;
                                switch(choice) {
                                    case 1: {
										cout << "Price: RS.100\nquantity: "; 
										cin>>quant;
										quantity[i]=quant;
										food[i]="Omelete";
										price[i]=100;
										i++;
										count++;
										break;}
                                    case 2: {
										cout << "Price: RS.150\nquantity: "; 
										cin>>quant;
										quantity[i]=quant;
										food[i]="Cheese omelete";
										price[i]=150;
										i++;
										count++;
									break;}
                                    case 3: {
										cout << "Price: RS.100\nquantity: "; 
										cin>>quant;
										quantity[i]=quant;
										food[i]="Half-Fry egg";
										price[i]=100;
										i++;
										count++;
									break;}
                                    case 4: {
										cout << "Price: RS.200\nquantity: "; 
										cin>>quant;
										quantity[i]=quant;
										food[i]="Full-Fry egg";
										price[i]=200;
										i++;
										count++;
									break;}
                                    case 5:
                                        cout<<"------Yiew your Cart------\n";
                                        cart(i,count,price,quantity,food);
                                        break;
                                    case 6:
                                        cout<<"------Edit your Cart------\n";
                                        editcart(count,price,quantity,food);
                                        break;
                                    default: cout << "Invalid choice!\n"; break;
                                }
                                break;
                            case 2:
                                cout << "[1] Paratha RS.70\n[2] Cheese paratha RS.100\n[3] Alu paratha RS.120\n[4]View Your Cart\n[5]Edit your cart\nChoose: ";
                                cin >> choice;
                                switch(choice) {
                                    case 1: 
										cout << "Price: RS.70\nquantity: "; 
										cin>>quant;
										quantity[i]=quant;
										food[i]="Paratha";
										price[i]=70;
										i++;
										count++;
										break;
                                    case 2: 
										cout << "Price: RS.100\nquantity: ";
										cin>>quant;
										quantity[i]=quant;
										food[i]="Cheese Paratha";
										price[i]=100;
										i++;
										count++; 
										break;
                                    case 3: 
										cout << "Price: RS.120\nquantity: "; 
										cin>>quant;
										quantity[i]=quant;
										food[i]="Alu Paratha";
										price[i]=120;
										i++;
										count++;
										break;
                                    case 4:
                                        cout<<"------Yiew your Cart------\n";
                                        cart(i,count,price,quantity,food);
                                        break;
                                    case 5:
                                    cout<<"------Edit your Cart------\n";
                                    editcart(count,price,quantity,food);
                                    break;
                                    default: cout << "Invalid choice!\n"; break;
                                }
                                break;
                            case 3:
                                cout<<"------Yiew your Cart------\n";
                                cart(i,count,price,quantity,food);
                                break;
                            case 4:
                            cout<<"------Edit your Cart------\n";
                            editcart(count,price,quantity,food);
                            break;    
                            default: cout << "Invalid choice!\n"; break;
                        }
                        break;

                    case 2:
                        cout << "[1] Pulao/Biriyani\n[2] Karahi/Handi\n[3] Daal\n[4] Keema\n[5]Yiew Your cart\n[6]Edit your Cart\nChoose: ";
                        cin >> choice;
                        switch(choice) {
                            case 1:
                                cout << "[1] Kabuli Pulao RS.200\n[2] Kabab Pulao RS.150\n[3] Tikka Pulao RS.500\n[4] Tikka Biriyani RS.400\n[5] Spicy Biriyani RS.350\n[6]View Your Cart\n[7]Edit your Cart\nChoose: ";
                                cin >> choice;
                                switch(choice) {
                                    case 1:
                                    cout << "Price: RS.200\nquantity: ";
                                    cin>>quant;
								    quantity[i]=quant;
								    food[i]="Kabuli pulao";
								    price[i]=200;
								    i++;
								    count++;
                                    break;
                                    case 2: 
                                    cout << "Price: RS.150\nquantity: ";
                                    cin>>quant;
								    quantity[i]=quant;
								    food[i]="Kabab Pulao";
								    price[i]=150;
								    i++;
								    count++;
                                    break;
                                    case 3:
                                    cout << "Price: RS.500\nquantity: ";
                                    cin>>quant;
								    quantity[i]=quant;
								    food[i]="Tikka Pulao";
								    price[i]=500;
								    i++;
								    count++;
                                    break;
                                    case 4:
                                    cout << "Price: RS.400\nquantity: "; 
                                    cin>>quant;
								    quantity[i]=quant;
								    food[i]="Tikka Biriyani";
								    price[i]=400;
								    i++;
								    count++;
                                    break;
                                    case 5:
                                    cout << "Price: RS.350\nquantity: "; 
                                    cin>>quant;
								    quantity[i]=quant;
								    food[i]="Spicy Biriyani";
								    price[i]=350;
								    i++;
								    count++;
                                    break;
                                    case 6:
                                        cout<<"------Yiew your Cart------\n";
                                        cart(i,count,price,quantity,food);
                                        break;
                                    case 7:
                                        cout<<"------Edit your Cart------\n";
                                        editcart(count,price,quantity,food);
                                        break; 
                                    default: cout << "Invalid choice!\n"; break;
                                }
                                break;
                            case 2:
                                cout << "[1] Karachi Karahi RS.300\n[2] White Karahi RS.200\n[3] Makhni Handi RS.400\n[4] White Handi RS.350\n[5]View Your Cart\n[6]Edit your Cart\nChoose: ";
                                cin >> choice;
                                switch(choice) {
                                    case 1: 
                                    cout << "Price: RS.300\nquantity: ";
                                    cin>>quant;
								    quantity[i]=quant;
								    food[i]="Karachi karahi";
								    price[i]=300;
								    i++;
								    count++;
                                    break;
                                    case 2:
                                    cout << "Price: RS.200\nquantity: "; 
                                    cin>>quant;
								    quantity[i]=quant;
								    food[i]="White karahi";
								    price[i]=200;
								    i++;
								    count++;
                                    break;
                                    case 3: 
                                    cout << "Price: RS.400\nquantity: "; 
                                    cin>>quant;
								    quantity[i]=quant;
								    food[i]="Makhni Handi";
								    price[i]=400;
								    i++;
								    count++;
                                    break;
                                    case 4: 
                                    cout << "Price: RS.350\nquantity: ";
                                    cin>>quant;
                                    quantity[i]=quant;
								    food[i]="White Handi";
								    price[i]=350;
								    i++;
								    count++;
                                    break;
                                    case 5:
                                        cout<<"------Yiew your Cart------\n";
                                        cart(i,count,price,quantity,food);
                                        break;
                                    case 6:
                                        cout<<"------Edit your Cart------\n";
                                        editcart(count,price,quantity,food);
                                        break;
                                    default: cout << "Invalid choice!\n"; break;
                                }
                                break;
                            case 3:
                                cout << "[1] Shahi daal RS.200\n[2] Daal Tikka RS.200\n[3] Daal Masoor RS.200\n[4]View Your Cart\n[5]Edit your Cart\nChoose: ";
                                cin >> choice;
                                switch(choice) {
                                    case 1: 
                                    cout << "Price: RS.200\nquantity: "; 
                                    cin>>quant;
								    quantity[i]=quant;
								    food[i]="Shahi daal";
								    price[i]=200;
								    i++;
								    count++;
                                    break;
                                    case 2: 
                                    cout << "Price: RS.200\nquantity: "; 
                                    cin>>quant;
								    quantity[i]=quant;
								    food[i]="Daal Tikka";
								    price[i]=200;
								    i++;
								    count++;
                                    break;
                                    case 3: 
                                    cout << "Price: RS.200\nquantity: "; 
                                    cin>>quant;
								    quantity[i]=quant;
								    food[i]="Daal Masoor";
								    price[i]=200;
								    i++;
								    count++;
                                    break;
                                    case 4:
                                        cout<<"------Yiew your Cart------\n";
                                        cart(i,count,price,quantity,food);
                                        break;
                                    case 5:
                                        cout<<"------Edit your Cart------\n";
                                        editcart(count,price,quantity,food);
                                        break;
                                    default: cout << "Invalid choice!\n"; break;
                                }
                                break;
                            case 4:
                                cout << "[1] Shahi Keema RS.120\n[2] Alu Keema RS.230\n[3] Fry Keema RS.300\n[4]View Your Cart\n[5]Edit your Cart\nChoose: ";
                                cin >> choice;
                                switch(choice) {
                                    case 1: 
                                    cout << "Price: RS.120\nquantity: "; 
                                    cin>>quant;
								    quantity[i]=quant;
								    food[i]="Shahi keema";
								    price[i]=120;
								    i++;
								    count++;
                                    break;
                                    case 2: 
                                    cout << "Price: RS.230\nquantity: "; 
                                    cin>>quant;
								    quantity[i]=quant;
								    food[i]="Alu keema";
								    price[i]=230;
								    i++;
								    count++;
                                    break;
                                    case 3: 
                                    cout << "Price: RS.300\nquantity: "; 
                                    cin>>quant;
								    quantity[i]=quant;
								    food[i]="Fry keema";
								    price[i]=300;
								    i++;
								    count++;
                                    break;
                                    case 4:
                                    cout<<"------Yiew your Cart------\n";
                                    cart(i,count,price,quantity,food);
                                    break;
                                    case 5:
                                    cout<<"------Edit your Cart------\n";
                                    editcart(count,price,quantity,food);
                                    break;
                                    default: cout << "Invalid choice!\nquantity"; break;
                                }
                                break;
                            case 5:
                                cout<<"------Yiew your Cart------\n";
                                cart(i,count,price,quantity,food);
                                break;
                            case 6:
                                cout<<"------Edit your Cart------\n";
                                editcart(count,price,quantity,food);
                                break;
                            default: cout << "Invalid choice!\n"; break;
                        }
                        break;
                    case 3:
                        cout<<"------Yiew your Cart------\n";
                        cart(i,count,price,quantity,food);
                        break;
                    case 4:
                        cout<<"------Edit your Cart------\n";
                        editcart(count,price,quantity,food);
                        break;
                    default: cout << "Invalid choice!\n"; break;
                }
                break;
            case 4:
            cout<<"------Yiew your Cart------\n";
            cart(i,count,price,quantity,food);
            break;
            case 5:
            cout<<"------Edit your Cart------\n";
            editcart(count,price,quantity,food);
            break;
            default:
                cout << "Invalid restaurant choice!\n";
                break;
        }
        cout << "Do you want to order again? (y/n): ";
        cin >> again;
    } while(again == 'y' || again == 'Y');
    return 0;
}

int cart(int i,int count,int price[],int quantity[],string food[]) {
    cout<<endl;
    if(count == 0)
    {
        emptycart();
        return 0;
    }
        cout << left << setw(25) << "Food"
         << setw(15) << "Quantity"
         << setw(10) << "Price" << endl << endl;
    for(int j=0;j<count;j++){
        cout << left << setw(25) << food[j]
             << setw(15) << quantity[j]
             << setw(10) << price[j] << endl;
    }
    return 0;
}
void emptycart()
{
    cout<<"Your cart is empty "<<endl;
}
void checkout(int bill) {
    string name, phone, location;                            //biling
    int deliveryCharges = 60;
    int totalBill = bill + deliveryCharges;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\n--------- CHECKOUT ---------\n";
    cout << "Enter your Name: ";
    getline(cin, name);
    cout << "Enter your Location: ";
    getline(cin, location);
    do{
    cout << "Enter your Phone Number: ";
    getline(cin, phone);
    if(phone.length() > 11 || phone.length() < 11)
    {
        cout<<"Enter a valid phone number !!"<<endl;
    }
    }while(phone.length() > 11 || phone.length() < 11);

    ofstream file("order_details.txt", ios::app);
    file << "--------- NEW ORDER ---------\n";
    file << "Name: " << name << endl;
    file<<"location:"<<location<<endl;
    file << "Phone: " << phone << endl;
    file << "Food Charges: Rs " << bill << endl;
    file << "Delivery Charges: Rs " << deliveryCharges << endl;
    file << "Total Bill: Rs " << totalBill << endl;
    file << "-----------------------------\n\n";
    file.close();
    delay(1000);
    system("cls");

    cout << "\n======== RECEIPT ========\n";
    cout << "Food charges     = Rs " << bill << endl;
    cout << "Delivery charges = Rs " << deliveryCharges << endl;
    cout << "------------------------------\n";
    cout << "Total bill       = Rs " << totalBill << endl;
    cout << "\nOrder will be delivered to:\n";
    cout << "Name:     "<<name<<endl;
    cout << "Location: " << location << endl;
    cout << "Contact:  " << phone << endl;
    cout << "\nThank you for ordering food from us!\n";
}
void editcart(int &count, int price[], int quantity[], string food[]) {
    if(count == 0) {
        emptycart();
        return;
    }

    int choice;
    do {
        cout << "\n------ EDIT CART ------\n";
        for(int i = 0; i < count; i++) {
            cout << i+1 << ". " << food[i]
                 << " | Qty: " << quantity[i]
                 << " | Price: Rs " << price[i] << endl;
        }
        

        cout << "\n1. Change Quantity\n2. Remove Item\n3. Clear Entire Cart\n4. View Cart\n5. Exit Edit\nChoose: ";
        cin >> choice;

        int itemNo;
        switch(choice) {
            case 1:  // Change Quantity
                cout << "Select item number: ";
                cin >> itemNo;
                itemNo--;
                if(itemNo < 0 || itemNo >= count) { cout << "Invalid item!\n"; break; }
                cout << "Enter new quantity: ";
                cin >> quantity[itemNo];
                cout << "Quantity updated successfully!\n";
                break;

            case 2:  // Remove Item
                cout << "Select item number: ";
                cin >> itemNo;
                itemNo--;
                if(itemNo < 0 || itemNo >= count) { cout << "Invalid item!\n"; break; }
                for(int i = itemNo; i < count-1; i++) {
                    food[i] = food[i+1];
                    price[i] = price[i+1];
                    quantity[i] = quantity[i+1];
                }
                count--;
                cout << "Item removed from cart!\n";
                break;

            case 3:  // Clear Entire Cart
                count = 0;
                cout << "Cart cleared successfully!\n";
                break;

            case 4:  // View Cart
                cart(count, count, price, quantity, food);
                break;

            case 5:  // Exit Edit
                cout << "Exiting edit menu.\n";
                break;

            default:
                cout << "Invalid choice!\n";
                break;
        }
    } while(choice != 5);
}