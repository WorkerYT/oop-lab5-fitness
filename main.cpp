#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Участник хранит своё состояние. Другие объекты меняют его через методы.
class Member {
private:
    int id;
    string name;
    bool briefingCompleted = false;
    int completedExercises = 0;
    int totalRepetitions = 0;

public:
    Member(int memberId, const string& memberName)
        : id(memberId), name(memberName) {}

    int getId() const { return id; }
    const string& getName() const { return name; }
    bool hasCompletedBriefing() const { return briefingCompleted; }
    int getCompletedExercises() const { return completedExercises; }
    int getTotalRepetitions() const { return totalRepetitions; }

    void completeBriefing() {
        briefingCompleted = true;
        cout << "  Участник прошёл вводный инструктаж.\n";
    }

    void performExercise(const string& exerciseName, int sets, int repetitions) {
        ++completedExercises;
        totalRepetitions += sets * repetitions;
        cout << "  " << exerciseName << ": " << sets
             << " подхода, по " << repetitions << " повторений.\n";
    }

    void showProgress() const {
        cout << "\nСОСТОЯНИЕ УЧАСТНИКА\n"
             << "Участник: " << name << " (№ " << id << ")\n"
             << "Инструктаж: " << (briefingCompleted ? "пройден" : "не пройден")
             << "\nВыполнено упражнений: " << completedExercises
             << "\nВсего повторений: " << totalRepetitions << "\n";
    }
};

// Общий тип всех услуг. Саму «услугу вообще» создать нельзя.
class Service {
private:
    int id;
    string name;
    int price;  // Целые рубли. Оплата и бонусы в этой программе не моделируются.

public:
    Service(int serviceId, const string& serviceName, int servicePrice)
        : id(serviceId), name(serviceName), price(servicePrice) {}

    int getId() const { return id; }
    const string& getName() const { return name; }
    int getPrice() const { return price; }

    // true — проведена; false — отказ. Реализацию выбирает реальный объект.
    virtual bool conduct(Member& member) const = 0;
    virtual ~Service() = default;
};

// Общее правило двух тренировочных услуг.
// Это учебное дополнение ООП, а не перенесённое ограничение из БД.
class TrainingService : public Service {
protected:
    virtual void performExercises(Member& member) const = 0;

public:
    TrainingService(int serviceId, const string& serviceName, int servicePrice)
        : Service(serviceId, serviceName, servicePrice) {}

    bool conduct(Member& member) const override {
        if (!member.hasCompletedBriefing()) {
            cout << "ОТКАЗ: участник сначала должен пройти вводный инструктаж.\n";
            return false;
        }

        // Внутри метода объекта вызывается виртуальный метод наследника.
        performExercises(member);
        return true;
    }
};

class Stretching : public TrainingService {
protected:
    void performExercises(Member& member) const override {
        cout << "  Проводится растяжка.\n";
        member.performExercise("Наклоны корпуса", 2, 10);
        member.performExercise("Повороты корпуса", 2, 12);
    }

public:
    Stretching() : TrainingService(1, "Индивидуальная растяжка", 1200) {}
};

class PersonalTraining : public TrainingService {
protected:
    void performExercises(Member& member) const override {
        cout << "  Проводится персональная тренировка.\n";
        member.performExercise("Приседания", 3, 10);
        member.performExercise("Подъём гантелей", 3, 12);
    }

public:
    PersonalTraining() : TrainingService(3, "Персональная тренировка", 1500) {}
};

class IntroBriefing : public Service {
public:
    IntroBriefing() : Service(2, "Вводный инструктаж", 500) {}

    bool conduct(Member& member) const override {
        if (member.hasCompletedBriefing()) {
            cout << "ОТКАЗ: участник уже прошёл вводный инструктаж.\n";
            return false;
        }

        cout << "  Объясняются правила безопасности и работы с оборудованием.\n";
        member.completeBriefing();
        return true;
    }
};

// Запись об успешно оказанной услуге: аналог строки ОКАЗАНИЕ_УСЛУГИ.
// Копии значений сохраняют факт оказания, а не ссылки на временные объекты.
class ServiceRecord {
private:
    int id;
    int memberId;
    int employeeId;
    int serviceId;
    string memberName;
    string employeeName;
    string serviceName;
    int price;

public:
    ServiceRecord(int recordId, int clientId, int trainerId,
                  int providedServiceId, const string& clientName,
                  const string& trainerName, const string& providedServiceName,
                  int providedPrice)
        : id(recordId), memberId(clientId), employeeId(trainerId),
          serviceId(providedServiceId), memberName(clientName),
          employeeName(trainerName), serviceName(providedServiceName),
          price(providedPrice) {}

    void show() const {
        cout << "Запись № " << id << ": услуга " << serviceId << " — "
             << serviceName << "\n"
             << "  Участник " << memberId << ": " << memberName << "\n"
             << "  Сотрудник " << employeeId << ": " << employeeName << "\n"
             << "  Стоимость при оказании: " << price << " руб.\n";
    }
};

class Employee {
private:
    int id;
    string name;
    // Аналог разрешений из РАЗРЕШЁННАЯ_УСЛУГА для одного сотрудника.
    vector<int> allowedServiceIds;

    bool canProvide(int serviceId) const {
        for (int allowedId : allowedServiceIds) {
            if (allowedId == serviceId) {
                return true;
            }
        }
        return false;
    }

public:
    Employee(int employeeId, const string& employeeName,
             const vector<int>& permissions)
        : id(employeeId), name(employeeName), allowedServiceIds(permissions) {}

    bool provideService(Member& member, const Service& service,
                        vector<ServiceRecord>& journal) const {
        cout << "\n" << name << " -> " << service.getName()
             << " -> " << member.getName() << "\n";

        if (!canProvide(service.getId())) {
            cout << "ОТКАЗ: сотруднику не разрешено оказывать эту услугу.\n";
            return false;
        }

        // Главный полиморфный вызов: сотрудник знает только общий тип Service.
        if (!service.conduct(member)) {
            return false;
        }

        // Запись создаётся только после разрешения и успешного проведения.
        const int recordId = static_cast<int>(journal.size()) + 1;
        journal.emplace_back(recordId, member.getId(), id, service.getId(),
                             member.getName(), name, service.getName(),
                             service.getPrice());
        cout << "УСПЕХ: создана запись об оказании № " << recordId << ".\n";
        return true;
    }
};

int main() {
    cout << "ФИТНЕС-КЛУБ. ВЗАИМОДЕЙСТВИЕ ОБЪЕКТОВ\n"
         << "Все данные учебные и находятся в памяти программы.\n";

    Member anna(1001, "Иванова Анна Сергеевна");

    // Наборы допусков заданы для демонстрации, без чтения живой БД.
    Employee smirnov(101, "Смирнов Иван", {2, 3});
    Employee kuznetsova(102, "Кузнецова Мария", {1, 2});
    Employee pavlov(104, "Павлов Андрей Сергеевич", {2});

    Stretching stretching;
    PersonalTraining personalTraining;
    IntroBriefing briefing;
    vector<ServiceRecord> journal;

    cout << "\n1. Попытка тренировки до инструктажа.\n";
    smirnov.provideService(anna, personalTraining, journal);

    cout << "\n2. Попытка оказать услугу без допуска сотрудника.\n";
    smirnov.provideService(anna, stretching, journal);

    cout << "\n3. Инструктаж меняет состояние участника.\n";
    pavlov.provideService(anna, briefing, journal);

    cout << "\n4. Та же тренировка теперь доступна.\n";
    smirnov.provideService(anna, personalTraining, journal);

    cout << "\n5. Другой сотрудник проводит другой вид тренировки.\n";
    kuznetsova.provideService(anna, stretching, journal);

    anna.showProgress();
    cout << "\nЖУРНАЛ ОКАЗАННЫХ УСЛУГ\n"
         << "Количество записей: " << journal.size() << "\n";
    for (const ServiceRecord& record : journal) {
        record.show();
    }
    return 0;
}
