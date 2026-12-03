#include <algorithm>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

int readInt(const string& message) {
    int value;
    while (true) {
        cout << message;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) throw runtime_error("Input has ended.");
        cout << "Error! Enter an integer.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readPositiveDouble(const string& message) {
    double value;
    while (true) {
        cout << message;
        if (cin >> value && value > 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) throw runtime_error("Input has ended.");
        cout << "Error! The value must be greater than zero.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readNonNegativeDouble(const string& message) {
    double value;
    while (true) {
        cout << message;
        if (cin >> value && value >= 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) throw runtime_error("Input has ended.");
        cout << "Error! The value cannot be negative.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readLine(const string& message) {
    string value;
    cout << message;
    getline(cin >> ws, value);
    if (!cin) throw runtime_error("Input has ended.");
    return value;
}

string currentDateTime() {
    time_t now = time(nullptr);
    tm localTime{};
#ifdef _MSC_VER
    if (localtime_s(&localTime, &now) != 0) {
        return "Unknown date";
    }
#else
    tm* timeInfo = localtime(&now);
    if (timeInfo == nullptr) {
        return "Unknown date";
    }
    localTime = *timeInfo;
#endif

    char buffer[32];
    strftime(buffer, sizeof(buffer), "%d.%m.%Y %H:%M", &localTime);
    return buffer;
}

class Service {
private:
    int id;
    string name;
    string description;
    double basePrice;
    double pricePerKg;

public:
    Service() : id(0), basePrice(0), pricePerKg(0) {}

    Service(int id, const string& name, const string& description,
        double basePrice, double pricePerKg)
        : id(id), name(name), description(description),
        basePrice(basePrice), pricePerKg(pricePerKg) {
    }

    int getId() const { return id; }
    string getName() const { return name; }
    string getDescription() const { return description; }
    double getBasePrice() const { return basePrice; }
    double getPricePerKg() const { return pricePerKg; }

    double calculatePrice(double weight) const {
        return basePrice + weight * pricePerKg;
    }

    void update(const string& newName, const string& newDescription,
        double newBasePrice, double newPricePerKg) {
        name = newName;
        description = newDescription;
        basePrice = newBasePrice;
        pricePerKg = newPricePerKg;
    }
};

class Order {
private:
    int id;
    string senderName;
    string recipientName;
    string senderCity;
    string recipientCity;
    string productDescription;
    double weight;
    int serviceId;
    string serviceName;
    double price;
    bool paid;
    string paymentMethod;
    string creationDate;

public:
    Order()
        : id(0), weight(0), serviceId(0), price(0), paid(false) {
    }

    Order(int id, const string& senderName, const string& recipientName,
        const string& senderCity, const string& recipientCity,
        const string& productDescription, double weight,
        int serviceId, const string& serviceName, double price,
        bool paid, const string& paymentMethod, const string& creationDate)
        : id(id), senderName(senderName), recipientName(recipientName),
        senderCity(senderCity), recipientCity(recipientCity),
        productDescription(productDescription), weight(weight),
        serviceId(serviceId), serviceName(serviceName), price(price),
        paid(paid), paymentMethod(paymentMethod), creationDate(creationDate) {
    }

    int getId() const { return id; }
    string getSenderName() const { return senderName; }
    string getRecipientName() const { return recipientName; }
    string getSenderCity() const { return senderCity; }
    string getRecipientCity() const { return recipientCity; }
    string getProductDescription() const { return productDescription; }
    double getWeight() const { return weight; }
    int getServiceId() const { return serviceId; }
    string getServiceName() const { return serviceName; }
    double getPrice() const { return price; }
    bool isPaid() const { return paid; }
    string getPaymentMethod() const { return paymentMethod; }
    string getCreationDate() const { return creationDate; }

    void setPayment(bool paymentStatus, const string& method) {
        paid = paymentStatus;
        paymentMethod = method;
    }
};

class NovaPoshta {
private:
    vector<Service> services;
    vector<Order> activeOrders;
    vector<Order> completedOrders;

    const string servicesFile = "services.txt";
    const string activeOrdersFile = "orders.txt";
    const string completedOrdersFile = "completed_orders.txt";

    Service* findService(int serviceId) {
        for (auto& service : services) {
            if (service.getId() == serviceId) {
                return &service;
            }
        }
        return nullptr;
    }

    int getNextServiceId() const {
        int maxId = 0;
        for (const auto& service : services) {
            maxId = max(maxId, service.getId());
        }
        return maxId + 1;
    }

    int getNextOrderId() const {
        int maxId = 0;
        for (const auto& order : activeOrders) {
            maxId = max(maxId, order.getId());
        }
        for (const auto& order : completedOrders) {
            maxId = max(maxId, order.getId());
        }
        return maxId + 1;
    }

    void writeOrderToFile(ostream& out, const Order& order) const {
        out << order.getId() << ' '
            << quoted(order.getSenderName()) << ' '
            << quoted(order.getRecipientName()) << ' '
            << quoted(order.getSenderCity()) << ' '
            << quoted(order.getRecipientCity()) << ' '
            << quoted(order.getProductDescription()) << ' '
            << setprecision(10) << order.getWeight() << ' '
            << order.getServiceId() << ' '
            << quoted(order.getServiceName()) << ' '
            << setprecision(10) << order.getPrice() << ' '
            << order.isPaid() << ' '
            << quoted(order.getPaymentMethod()) << ' '
            << quoted(order.getCreationDate()) << '\n';
    }

    void writeReceipt(ostream& out, const Order& order) const {
        out << "==============================================\n";
        out << "             NOVA POSHTA - RECEIPT           \n";
        out << "==============================================\n";
        out << "Order number: " << order.getId() << '\n';
        out << "Order date:      " << order.getCreationDate() << '\n';
        out << "Sender:          " << order.getSenderName() << '\n';
        out << "Sender city:     " << order.getSenderCity() << '\n';
        out << "Recipient:       " << order.getRecipientName() << '\n';
        out << "Recipient city:  " << order.getRecipientCity() << '\n';
        out << "Item description: " << order.getProductDescription() << '\n';
        out << "Weight:          " << fixed << setprecision(2)
            << order.getWeight() << " kg\n";
        out << "Service:         " << order.getServiceName() << '\n';
        out << "Price:           " << fixed << setprecision(2)
            << order.getPrice() << " UAH\n";
        out << "Payment:         "
            << (order.isPaid() ? "Paid" : "Pay on delivery") << '\n';
        if (order.isPaid()) {
            out << "Payment method:  " << order.getPaymentMethod() << '\n';
        }
        out << "==============================================\n";
        out << "Thank you for using our services!\n";
    }

    void printReceipt(const Order& order) const {
        cout << '\n';
        writeReceipt(cout, order);

        string fileName = "receipt_" + to_string(order.getId()) + ".txt";
        ofstream receiptFile(fileName);
        if (receiptFile.is_open()) {
            writeReceipt(receiptFile, order);
            cout << "The receipt has also been saved to " << fileName << ".\n";
        }
        else {
            cout << "Could not create the receipt file.\n";
        }
    }

    void showOrder(const Order& order, bool completed) const {
        cout << "----------------------------------------------\n";
        cout << "Order number: " << order.getId() << '\n';
        cout << "Sender: " << order.getSenderName()
            << " (" << order.getSenderCity() << ")\n";
        cout << "Recipient: " << order.getRecipientName()
            << " (" << order.getRecipientCity() << ")\n";
        cout << "Item: " << order.getProductDescription() << '\n';
        cout << "Weight: " << fixed << setprecision(2)
            << order.getWeight() << " kg\n";
        cout << "Service: " << order.getServiceName() << '\n';
        cout << "Price: " << fixed << setprecision(2)
            << order.getPrice() << " UAH\n";
        cout << "Payment: " << (order.isPaid() ? "paid" : "not paid") << '\n';
        cout << "Status: " << (completed ? "delivered" : "in transit") << '\n';
        cout << "Order date: " << order.getCreationDate() << '\n';
    }

public:
    NovaPoshta() {
        loadData();
    }

    void loadData() {
        services.clear();
        activeOrders.clear();
        completedOrders.clear();

        ifstream servicesInput(servicesFile);
        if (servicesInput.is_open()) {
            int id;
            string name, description;
            double basePrice, pricePerKg;
            while (servicesInput >> id >> quoted(name) >> quoted(description)
                >> basePrice >> pricePerKg) {
                services.emplace_back(id, name, description, basePrice, pricePerKg);
            }
        }

        if (services.empty()) {
            services.emplace_back(1, "Documents", "Document delivery", 70.0, 0.0);
            services.emplace_back(2, "Parcel", "Standard parcel delivery", 80.0, 15.0);
            services.emplace_back(3, "Cargo", "Large cargo delivery", 120.0, 20.0);
            saveServices();
        }

        ifstream ordersInput(activeOrdersFile);
        if (ordersInput.is_open()) {
            loadOrdersFromStream(ordersInput, activeOrders);
        }

        ifstream completedInput(completedOrdersFile);
        if (completedInput.is_open()) {
            loadOrdersFromStream(completedInput, completedOrders);
        }
    }

    void loadOrdersFromStream(istream& in, vector<Order>& destination) {
        int id, serviceId;
        string sender, recipient, senderCity, recipientCity;
        string description, serviceName, paymentMethod, creationDate;
        double weight, price;
        bool paid;

        while (in >> id >> quoted(sender) >> quoted(recipient)
            >> quoted(senderCity) >> quoted(recipientCity)
            >> quoted(description) >> weight >> serviceId
            >> quoted(serviceName) >> price >> paid
            >> quoted(paymentMethod) >> quoted(creationDate)) {
            destination.emplace_back(id, sender, recipient, senderCity,
                recipientCity, description, weight, serviceId, serviceName,
                price, paid, paymentMethod, creationDate);
        }
    }

    void saveServices() const {
        ofstream out(servicesFile);
        if (!out.is_open()) {
            cout << "Error saving the services file.\n";
            return;
        }

        for (const auto& service : services) {
            out << service.getId() << ' '
                << quoted(service.getName()) << ' '
                << quoted(service.getDescription()) << ' '
                << setprecision(10) << service.getBasePrice() << ' '
                << setprecision(10) << service.getPricePerKg() << '\n';
        }
    }

    void saveActiveOrders() const {
        ofstream out(activeOrdersFile);
        if (!out.is_open()) {
            cout << "Error saving active orders.\n";
            return;
        }
        for (const auto& order : activeOrders) {
            writeOrderToFile(out, order);
        }
    }

    void saveCompletedOrders() const {
        ofstream out(completedOrdersFile);
        if (!out.is_open()) {
            cout << "Error saving completed orders.\n";
            return;
        }
        for (const auto& order : completedOrders) {
            writeOrderToFile(out, order);
        }
    }

    void saveAll() const {
        saveServices();
        saveActiveOrders();
        saveCompletedOrders();
    }

    void showServices() const {
        cout << "\n========== SERVICES LIST ==========" << '\n';
        if (services.empty()) {
            cout << "There are no services yet.\n";
            return;
        }

        for (const auto& service : services) {
            cout << "ID: " << service.getId() << '\n';
            cout << "Name: " << service.getName() << '\n';
            cout << "Description: " << service.getDescription() << '\n';
            cout << "Base price: " << fixed << setprecision(2)
                << service.getBasePrice() << " UAH\n";
            cout << "Additional price per kg: " << fixed << setprecision(2)
                << service.getPricePerKg() << " UAH\n";
            cout << "-----------------------------------\n";
        }
    }

    void addService() {
        cout << "\n========== ADD SERVICE ==========" << '\n';
        string name = readLine("Service name: ");
        string description = readLine("Service description: ");
        double basePrice = readNonNegativeDouble("Base price (UAH): ");
        double pricePerKg = readNonNegativeDouble("Additional price per kg (UAH): ");

        services.emplace_back(getNextServiceId(), name, description,
            basePrice, pricePerKg);
        saveServices();
        cout << "Service added successfully.\n";
    }

    void editService() {
        showServices();
        if (services.empty()) return;

        int id = readInt("Enter the service ID to edit: ");
        Service* service = findService(id);
        if (service == nullptr) {
            cout << "No service found with this ID.\n";
            return;
        }

        string name = readLine("New name: ");
        string description = readLine("New description: ");
        double basePrice = readNonNegativeDouble("New base price (UAH): ");
        double pricePerKg = readNonNegativeDouble("New additional price per kg (UAH): ");

        service->update(name, description, basePrice, pricePerKg);
        saveServices();
        cout << "Service updated successfully.\n";
    }

    void deleteService() {
        showServices();
        if (services.empty()) return;

        int id = readInt("Enter the service ID to delete: ");

        for (const auto& order : activeOrders) {
            if (order.getServiceId() == id) {
                cout << "Cannot delete this service because it is used "
                    << "in active order #" << order.getId() << ".\n";
                return;
            }
        }

        auto it = remove_if(services.begin(), services.end(),
            [id](const Service& service) { return service.getId() == id; });

        if (it == services.end()) {
            cout << "No service found with this ID.\n";
            return;
        }

        services.erase(it, services.end());
        saveServices();
        cout << "Service deleted successfully.\n";
    }

    void createOrder() {
        if (services.empty()) {
            cout << "Please add at least one service first.\n";
            return;
        }

        cout << "\n========== CREATE SHIPMENT ==========" << '\n';
        string sender = readLine("Sender full name: ");
        string senderCity = readLine("Sender city: ");
        string recipient = readLine("Recipient full name: ");
        string recipientCity = readLine("Recipient city: ");
        string description = readLine("Item description: ");
        double weight = readPositiveDouble("Item weight (kg): ");

        showServices();
        int serviceId = readInt("Enter the ID of the selected service: ");
        Service* service = findService(serviceId);
        if (service == nullptr) {
            cout << "No service found with this ID. The order was not created.\n";
            return;
        }

        double price = service->calculatePrice(weight);
        cout << "\nCalculated delivery price: " << fixed << setprecision(2)
            << price << " UAH\n";
        cout << "1. Pay now\n";
        cout << "2. Pay on delivery\n";

        int paymentChoice;
        do {
            paymentChoice = readInt("Choose a payment option: ");
            if (paymentChoice != 1 && paymentChoice != 2) {
                cout << "Choose 1 or 2.\n";
            }
        } while (paymentChoice != 1 && paymentChoice != 2);

        bool paid = false;
        string paymentMethod = "Pay on delivery";
        if (paymentChoice == 1) {
            cout << "1. Cash\n2. Bank card\n";
            int methodChoice;
            do {
                methodChoice = readInt("Choose a payment method: ");
                if (methodChoice != 1 && methodChoice != 2) {
                    cout << "Choose 1 or 2.\n";
                }
            } while (methodChoice != 1 && methodChoice != 2);

            paid = true;
            paymentMethod = (methodChoice == 1) ? "Cash" : "Bank card";
            cout << "Payment of " << fixed << setprecision(2)
                << price << " UAH has been accepted (simulation).\n";
        }

        Order order(getNextOrderId(), sender, recipient, senderCity,
            recipientCity, description, weight, serviceId,
            service->getName(), price, paid, paymentMethod,
            currentDateTime());

        activeOrders.push_back(order);
        saveActiveOrders();
        printReceipt(order);
        cout << "Order successfully registered in the database.\n";
    }

    void showActiveOrders() const {
        cout << "\n========== ACTIVE ORDERS ==========" << '\n';
        if (activeOrders.empty()) {
            cout << "There are no active orders.\n";
            return;
        }
        for (const auto& order : activeOrders) {
            showOrder(order, false);
        }
    }

    void showCompletedOrders() const {
        cout << "\n========== COMPLETED ORDERS ==========" << '\n';
        if (completedOrders.empty()) {
            cout << "There are no completed orders yet.\n";
            return;
        }
        for (const auto& order : completedOrders) {
            showOrder(order, true);
        }
    }

    void markOrderDelivered() {
        if (activeOrders.empty()) {
            cout << "There are no active orders to deliver.\n";
            return;
        }

        showActiveOrders();
        int id = readInt("Enter the number of the order that has been delivered: ");

        auto it = find_if(activeOrders.begin(), activeOrders.end(),
            [id](const Order& order) { return order.getId() == id; });

        if (it == activeOrders.end()) {
            cout << "No active order found with this number.\n";
            return;
        }

        Order deliveredOrder = *it;

        if (!deliveredOrder.isPaid()) {
            cout << "The order has not been paid yet. Accept payment now?\n";
            cout << "1. Yes\n2. No, cancel delivery confirmation\n";
            int choice;
            do {
                choice = readInt("Your choice: ");
                if (choice != 1 && choice != 2) cout << "Choose 1 or 2.\n";
            } while (choice != 1 && choice != 2);

            if (choice == 2) {
                cout << "Delivery confirmation cancelled.\n";
                return;
            }

            cout << "1. Cash\n2. Bank card\n";
            int methodChoice;
            do {
                methodChoice = readInt("Payment method: ");
                if (methodChoice != 1 && methodChoice != 2) {
                    cout << "Choose 1 or 2.\n";
                }
            } while (methodChoice != 1 && methodChoice != 2);

            deliveredOrder.setPayment(true,
                methodChoice == 1 ? "Cash" : "Bank card");
            cout << "Payment accepted (simulation).\n";
        }

        completedOrders.push_back(deliveredOrder);
        activeOrders.erase(it);
        saveActiveOrders();
        saveCompletedOrders();

        cout << "Order #" << id
            << " has been marked as delivered and moved to the completed orders file.\n";
    }

    void run() {
        int choice;
        do {
            cout << "\n\n==============================================\n";
            cout << "       NOVA POSHTA INFORMATION SYSTEM       \n";
            cout << "==============================================\n";
            cout << "1. View postal services\n";
            cout << "2. Add a service\n";
            cout << "3. Edit a service\n";
            cout << "4. Delete a service\n";
            cout << "5. Create a new shipment\n";
            cout << "6. View active orders\n";
            cout << "7. Mark an order as delivered\n";
            cout << "8. View completed orders\n";
            cout << "9. Save all data\n";
            cout << "0. Exit\n";
            cout << "==============================================\n";

            choice = readInt("Select a menu option: ");

            switch (choice) {
            case 1: showServices(); break;
            case 2: addService(); break;
            case 3: editService(); break;
            case 4: deleteService(); break;
            case 5: createOrder(); break;
            case 6: showActiveOrders(); break;
            case 7: markOrderDelivered(); break;
            case 8: showCompletedOrders(); break;
            case 9:
                saveAll();
                cout << "All data has been saved successfully.\n";
                break;
            case 0:
                saveAll();
                cout << "Data saved. The program has finished.\n";
                break;
            default:
                cout << "Invalid menu option. Please try again.\n";
            }
        } while (choice != 0);
    }
};

int main() {
    NovaPoshta postOffice;
    try {
        postOffice.run();
    }
    catch (const runtime_error&) {
        cout << "\nInput has ended. Saving data and exiting the program.\n";
        postOffice.saveAll();
    }
    return 0;
}
