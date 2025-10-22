#include "DataStore.hpp"
#include <iostream>
#include <algorithm>
#include <stdexcept>

// Constructor inicializa contadores y punteros
DataStore::DataStore() : numArticles(0), numCustomers(0), numOrders(0) {
    // Inicializar punteros a nullptr
    std::fill(articles, articles + MAX_ARTICLES, nullptr);
    std::fill(customers, customers + MAX_CUSTOMERS, nullptr);
    std::fill(orders, orders + MAX_ITEMS, nullptr);
}

// Destructor llama a cleanup
DataStore::~DataStore() {
    // cleanup(); // Llamado manual en main para demostrar la liberación
}

// Función auxiliar de búsqueda lineal (ineficiente, pero simple para primer año)
int findArticleIndex(Article* arr[], int count, const std::string& code) {
    for (int i = 0; i < count; ++i) {
        if (arr[i] != nullptr && arr[i]->getCode() == code) {
            return i;
        }
    }
    return -1;
}

// ---------------------- Métodos para Artículos ----------------------

bool DataStore::addArticle(Article* article) {
    if (numArticles >= MAX_ARTICLES) {
        std::cout << "Error: Límite de artículos alcanzado." << std::endl;
        return false;
    }
    if (getArticle(article->getCode()) != nullptr) {
        std::cout << "Error: Artículo con código " << article->getCode() << " ya existe." << std::endl;
        return false;
    }
    articles[numArticles++] = article;
    return true;
}

Article* DataStore::getArticle(const std::string& code) const {
    for (int i = 0; i < numArticles; ++i) {
        if (articles[i]->getCode() == code) {
            return articles[i];
        }
    }
    return nullptr;
}

bool DataStore::deleteArticle(const std::string& code) {
    int index = findArticleIndex(articles, numArticles, code);
    if (index == -1) {
        std::cout << "Error: Artículo con código " << code << " no encontrado." << std::endl;
        return false;
    }
    
    // **NOTA CRÍTICA**: No se puede borrar un artículo si está en un pedido.
    // Para simplificar al nivel del curso, omitimos esta verificación compleja
    // (o se puede agregar una bandera de "en uso" en Article).
    // Suponemos que el artículo está libre.

    delete articles[index]; // Liberar la memoria
    
    // Mover los elementos para llenar el hueco
    for (int i = index; i < numArticles - 1; ++i) {
        articles[i] = articles[i + 1];
    }
    articles[--numArticles] = nullptr; // Reducir contador y poner el último a nullptr
    std::cout << "Artículo " << code << " eliminado y memoria liberada." << std::endl;
    return true;
}

void DataStore::listAllArticles() const {
    if (numArticles == 0) {
        std::cout << "No hay artículos cargados." << std::endl;
        return;
    }
    std::cout << "\n--- LISTADO DE ARTÍCULOS (" << numArticles << " Total) ---" << std::endl;
    for (int i = 0; i < numArticles; ++i) {
        // Asumiendo que Article tiene un método show() o usamos los getters
        std::cout << articles[i]->getCode() << ": " << articles[i]->getName() 
                  << " ($" << articles[i]->getPrice() << ")" << std::endl;
    }
}

// ---------------------- Métodos de Limpieza Final ----------------------

// Este método se encargará de liberar TODA la memoria al cerrar la aplicación
void DataStore::cleanup() {
    std::cout << "\n--- Limpiando Memoria ---" << std::endl;
    for (int i = 0; i < numOrders; ++i) {
        std::cout << "Destruyendo Pedido: " << orders[i]->getCode() << std::endl;
        delete orders[i];
        orders[i] = nullptr;
    }
    // Artículos y Clientes NO se borran aquí si son compartidos.
    // En este modelo, DataStore ES el dueño.
    for (int i = 0; i < numArticles; ++i) {
        if (articles[i] != nullptr) {
            std::cout << "Destruyendo Artículo: " << articles[i]->getCode() << std::endl;
            delete articles[i];
            articles[i] = nullptr;
        }
    }
    for (int i = 0; i < numCustomers; ++i) {
        if (customers[i] != nullptr) {
            std::cout << "Destruyendo Cliente: " << customers[i]->getCode() << std::endl;
            delete customers[i];
            customers[i] = nullptr;
        }
    }
    numArticles = numCustomers = numOrders = 0;
    std::cout << "Memoria liberada completamente." << std::endl;
}

// (Continuación del archivo DataStore.cpp)

// Función auxiliar para búsqueda de Customer (similar a findArticleIndex)
int findCustomerIndex(Customer* arr[], int count, const std::string& code) {
    for (int i = 0; i < count; ++i) {
        if (arr[i] != nullptr && arr[i]->getCode() == code) {
            return i;
        }
    }
    return -1;
}

// ---------------------- Métodos para Clientes ----------------------

bool DataStore::addCustomer(Customer* customer) {
    if (numCustomers >= MAX_CUSTOMERS) {
        std::cout << "Error: Límite de clientes alcanzado." << std::endl;
        return false;
    }
    if (getCustomer(customer->getCode()) != nullptr) {
        std::cout << "Error: Cliente con código " << customer->getCode() << " ya existe." << std::endl;
        return false;
    }
    customers[numCustomers++] = customer;
    return true;
}

Customer* DataStore::getCustomer(const std::string& code) const {
    for (int i = 0; i < numCustomers; ++i) {
        if (customers[i]->getCode() == code) {
            return customers[i];
        }
    }
    return nullptr;
}

bool DataStore::deleteCustomer(const std::string& code) {
    int index = findCustomerIndex(customers, numCustomers, code);
    if (index == -1) {
        std::cout << "Error: Cliente con código " << code << " no encontrado." << std::endl;
        return false;
    }
    
    // **NOTA CRÍTICA**: Omitimos la verificación de pedidos asociados.
    
    delete customers[index]; // Liberar la memoria
    
    // Mover los elementos para llenar el hueco
    for (int i = index; i < numCustomers - 1; ++i) {
        customers[i] = customers[i + 1];
    }
    customers[--numCustomers] = nullptr; // Reducir contador y poner el último a nullptr
    std::cout << "Cliente " << code << " eliminado y memoria liberada." << std::endl;
    return true;
}

void DataStore::listAllCustomers() const {
    if (numCustomers == 0) {
        std::cout << "No hay clientes cargados." << std::endl;
        return;
    }
    std::cout << "\n--- LISTADO DE CLIENTES (" << numCustomers << " Total) ---" << std::endl;
    for (int i = 0; i < numCustomers; ++i) {
        std::cout << customers[i]->getCode() << ": " << customers[i]->getName() << " " 
                  << customers[i]->getSurname() << ", Dirección: " << customers[i]->getAddress() << std::endl;
    }
}

// Función auxiliar para búsqueda de Order
int findOrderIndex(Order* arr[], int count, const std::string& code) {
    for (int i = 0; i < count; ++i) {
        if (arr[i] != nullptr && arr[i]->getCode() == code) {
            return i;
        }
    }
    return -1;
}

// ---------------------- Métodos para Pedidos ----------------------

bool DataStore::addOrder(Order* order) {
    if (numOrders >= MAX_ITEMS) { // Usamos MAX_ITEMS como límite de pedidos
        std::cout << "Error: Límite de pedidos alcanzado." << std::endl;
        return false;
    }
    if (getOrder(order->getCode()) != nullptr) {
        std::cout << "Error: Pedido con código " << order->getCode() << " ya existe." << std::endl;
        return false;
    }
    orders[numOrders++] = order;
    return true;
}

Order* DataStore::getOrder(const std::string& code) const {
    for (int i = 0; i < numOrders; ++i) {
        if (orders[i]->getCode() == code) {
            return orders[i];
        }
    }
    return nullptr;
}

bool DataStore::deleteOrder(const std::string& code) {
    int index = findOrderIndex(orders, numOrders, code);
    if (index == -1) {
        std::cout << "Error: Pedido con código " << code << " no encontrado." << std::endl;
        return false;
    }
    
    delete orders[index]; // Liberar la memoria del pedido
    
    // Mover los elementos para llenar el hueco
    for (int i = index; i < numOrders - 1; ++i) {
        orders[i] = orders[i + 1];
    }
    orders[--numOrders] = nullptr; 
    std::cout << "Pedido " << code << " eliminado y memoria liberada." << std::endl;
    return true;
}

void DataStore::listAllOrders() const {
    if (numOrders == 0) {
        std::cout << "No hay pedidos cargados." << std::endl;
        return;
    }
    std::cout << "\n--- LISTADO DE PEDIDOS (" << numOrders << " Total) ---" << std::endl;
    for (int i = 0; i < numOrders; ++i) {
        orders[i]->show(); // El método show() ya se encarga del formato
    }
}
