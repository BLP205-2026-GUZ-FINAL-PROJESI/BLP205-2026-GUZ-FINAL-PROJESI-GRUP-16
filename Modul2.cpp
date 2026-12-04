#include "Modul2.h"
#include "Queue.h"
#include "Stack.h"

#include <iostream>
#include <sstream>
#include <string>

namespace {

bool readText(const std::string& prompt, std::string& value) {
    while (true) {
        std::cout << prompt;

        if (!std::getline(std::cin, value)) {
            return false;
        }

        if (value.find_first_not_of(" \t\r\n") != std::string::npos) {
            return true;
        }

        std::cout << "Giris bos olamaz. Lutfen tekrar deneyin.\n";
    }
}

bool readChoice(const std::string& prompt, int minValue, int maxValue, int& value) {
    std::string line;

    while (true) {
        std::cout << prompt;

        if (!std::getline(std::cin, line)) {
            return false;
        }

        std::stringstream input(line);
        char extra;

        if ((input >> value) && !(input >> extra) &&
            value >= minValue && value <= maxValue) {
            return true;
        }

        std::cout << "Gecersiz secim. Lutfen su aralikta bir sayi girin: "
                  << minValue << " and " << maxValue << ".\n";
    }
}

void addStudent(StudentQueue& queue, ActionStack& history) {
    Student student;

    std::cout << "\n--- Bekleme kuyruguna ogrenci ekle ---\n";

    if (!readText("Ogrenci numarasi: ", student.studentNo) ||
        !readText("Ad soyad: ", student.fullName) ||
        !readText("Istenen kitap: ", student.requestedBook)) {
        return;
    }

    queue.enqueue(student);

    Action action;
    action.type = ENQUEUE_ACTION;
    action.student = student;
    action.description = "ENQUEUE - " + student.fullName + " (" +
                         student.studentNo + ") kuyruga eklendi.";
    history.push(action);

    std::cout << "Ogrenci kuyrugun sonuna eklendi.\n";
}

void serveNextStudent(StudentQueue& queue, ActionStack& history) {
    Student student;

    if (!queue.dequeue(student)) {
        std::cout << "Kuyruk bos. Sirada hizmet verilecek ogrenci yok.\n";
        return;
    }

    Action action;
    action.type = DEQUEUE_ACTION;
    action.student = student;
    action.description = "DEQUEUE - " + student.fullName + " (" +
                         student.studentNo + ") icin hizmet islemi yapildi.";
    history.push(action);

    std::cout << "Siradaki ogrenci: " << student.fullName
              << " | Ogrenci No: " << student.studentNo
              << " | Kitap: " << student.requestedBook << "\n";
}

void undoLastAction(StudentQueue& queue, ActionStack& history) {
    Action action;

    if (!history.peek(action)) {
        std::cout << "Geri alinacak islem bulunmuyor.\n";
        return;
    }

    if (action.type == ENQUEUE_ACTION) {
        Student removedStudent;

        if (!queue.removeRear(removedStudent)) {
            std::cout << "Geri alma basarisiz: kuyruk bos.\n";
            return;
        }

        std::cout << "Geri alma tamamlandi: son eklenen ogrenci kuyruktan cikarildi.\n";
    } else {
        queue.addFront(action.student);
        std::cout << "Geri alma tamamlandi: son hizmet verilen ogrenci kuyrugun basina eklendi.\n";
    }

    Action removedAction;
    history.pop(removedAction);
    std::cout << "Geri alinan islem: " << action.description << "\n";
}

void printMenu() {
    std::cout << "\n===============================================\n";
    std::cout << "       MODUL 2 - YIGIN (STACK) VE KUYRUK (QUEUE)\n";
    std::cout << "===============================================\n";
    std::cout << "1. Bekleme kuyruguna ogrenci ekle (Enqueue)\n";
    std::cout << "2. Siradaki ogrenciye hizmet ver (Dequeue)\n";
    std::cout << "3. Bekleme kuyrugunu listele (FIFO)\n";
    std::cout << "4. Islem gecmisini listele (Stack - LIFO)\n";
    std::cout << "5. Son islemi geri al (Stack - Pop/Undo)\n";
    std::cout << "6. Son islemi goster (Stack - Peek/Top)\n";
    std::cout << "0. Ana menuye don\n";
    std::cout << "-----------------------------------------------\n";
}

} // namespace

void runModul2() {
    StudentQueue queue;
    ActionStack history;
    bool running = true;

    while (running) {
        printMenu();

        int choice = 0;
        if (!readChoice("Seciminiz: ", 0, 6, choice)) {
            std::cout << "\nGirdi akisi kapandi. Ana menuye donuluyor.\n";
            break;
        }

        switch (choice) {
            case 1:
                addStudent(queue, history);
                break;
            case 2:
                serveNextStudent(queue, history);
                break;
            case 3:
                queue.display();
                break;
            case 4:
                history.display();
                break;
            case 5:
                undoLastAction(queue, history);
                break;
            case 6: {
                Action action;
                if (history.peek(action)) {
                    std::cout << "Son islem: " << action.description << "\n";
                } else {
                    std::cout << "Islem gecmisi bos.\n";
                }
                break;
            }
            case 0:
                running = false;
                std::cout << "Ana menuye donuluyor...\n";
                break;
        }
    }

    // Queue and Stack destructors release all remaining nodes.
}
