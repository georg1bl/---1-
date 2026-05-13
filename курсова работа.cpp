#include <iostream>
#include <string>
using namespace std;

class Robot {
protected:
	string name;
	int year;

public:
	Robot() {
		name = "unknown";
		year = 2000;
	}

	Robot(string n, int y = 2020) {
		name = n;
		year = y;
	}

	virtual void printInfo() = 0;

	void turnOn() {
		cout << name << " e vklyuchen." << endl;
	}

	void turnOff() {
		cout << name << " e izklyuchen." << endl;
	}

	virtual ~Robot() {}
};

class IndustrialRobot : public Robot {
protected:
	double maxLoad;
	string manufacturer;

public:
	IndustrialRobot() {
		maxLoad = 50.0;
		manufacturer = "unknown";
	}

	IndustrialRobot(string n, int y = 2020, double load = 50.0, string m = "Generic") : Robot(n, y) {
		maxLoad = load;
		manufacturer = m;
	}

	void liftObject(double kg) {
		if (kg <= maxLoad) {
			cout << name << " vdiga obekt ot " << kg << " kg." << endl;
		}
		else {
			cout << name << ": obektyt e tvarde tezak! Max: " << maxLoad << " kg." << endl;
		}
	}

	void performTask() {
		cout << name << " izvurshva industrialna zadacha." << endl;
	}

	void printInfo() {
		cout << "=== IndustrialRobot ===" << endl;
		cout << "Ime: " << name << endl;
		cout << "Godina: " << year << endl;
		cout << "Proizvoditel: " << manufacturer << endl;
		cout << "Max tovar: " << maxLoad << " kg" << endl;
		cout << "Naslednik: AssemblyRobot, PaintingRobot" << endl;
	}
};

class AssemblyRobot : public IndustrialRobot {
protected:
	int numArms;
	string assemblyLine;

public:
	AssemblyRobot() {
		numArms = 2;
		assemblyLine = "Line-A";
	}

	AssemblyRobot(string n, int y = 2020, double load = 30.0, string m = "Fanuc",
		int arms = 4, string line = "Line-A") : IndustrialRobot(n, y, load, m) {
		numArms = arms;
		assemblyLine = line;
	}

	void assemblePart(string part) {
		cout << name << " sglobqva chast: " << part << "  (ruce: " << numArms << ")" << endl;
	}

	void changeLine(string newLine) {
		cout << name << " preminava ot " << assemblyLine << " na " << newLine << endl;
		assemblyLine = newLine;
	}

	void printInfo() {
		cout << "--- AssemblyRobot (Naslednik na IndustrialRobot) ---" << endl;
		cout << "Ime: " << name << endl;
		cout << "Godina: " << year << endl;
		cout << "Proizvoditel: " << manufacturer << endl;
		cout << "Max tovar: " << maxLoad << " kg" << endl;
		cout << "Broi ruce: " << numArms << endl;
		cout << "Liniq: " << assemblyLine << endl;
		cout << "Naslednik: WeldingRobot" << endl;
	}
};

class PaintingRobot : public IndustrialRobot {
private:
	string paintColor;
	double tankLiters;

public:
	PaintingRobot() {
		paintColor = "white";
		tankLiters = 10.0;
	}

	PaintingRobot(string n, int y = 2022, double load = 15.0, string m = "ABB",
		string color = "white", double tank = 10.0) : IndustrialRobot(n, y, load, m) {
		paintColor = color;
		tankLiters = tank;
	}

	void paintSurface(string surface) {
		if (tankLiters > 0) {
			cout << name << " boqdisva: " << surface << " v cvqt: " << paintColor << endl;
			tankLiters -= 1.0;
		}
		else {
			cout << name << ": rezervoarut e prazen! Trqbva dopulvane." << endl;
		}
	}

	void refillPaint(double liters) {
		tankLiters += liters;
		cout << name << ": Boyata e dopylnena. => Sega: " << tankLiters << " l." << endl;
	}

	void changeColor(string newColor) {
		cout << name << ": smqna na cvqt: " << paintColor << " --> " << newColor << endl;
		paintColor = newColor;
	}

	void printInfo() override {
		cout << "--- PaintingRobot (Naslednik na IndustrialRobot) ---" << endl;
		cout << "Ime: " << name << endl;
		cout << "Godina: " << year << endl;
		cout << "Proizvoditel: " << manufacturer << endl;
		cout << "Max tovar: " << maxLoad << " kg" << endl;
		cout << "Tsyat: " << paintColor << endl;
		cout << "Rezervoar: " << tankLiters << " l." << endl;
	}
};

class ServiceRobot : public Robot {
protected:
	string location;
	bool hasWifi;

public:
	ServiceRobot() {
		location = "unknown";
		hasWifi = false;
	}

	ServiceRobot(string n, int y = 2021, string loc = "Office", bool wifi = true) : Robot(n, y) {
		location = loc;
		hasWifi = wifi;
	}

	void greet(string person) {
		cout << name << ": Dobre doshli, " << person << "!" << endl;
	}

	void moveTo(string dest) {
		cout << name << " se premestava kym: " << dest << endl;
	}

	void printInfo() {
		cout << "=== ServiceRobot ===" << endl;
		cout << "Ime: " << name << endl;
		cout << "Godina: " << year << endl;
		cout << "Mestopolojenie: " << location << endl;
		cout << "WiFi: " << (hasWifi ? "da" : "ne") << endl;
		cout << "Naslednik: CleaningRobot, ReceptionRobot" << endl;
	}
};

class CleaningRobot : public ServiceRobot {
private:
	double tankCapacity;
	string mode;

public:
	CleaningRobot() {
		tankCapacity = 5.0;
		mode = "Vacuum";
	}

	CleaningRobot(string n, int y = 2022, string loc = "Office", bool wifi = true,
		double tank = 5.0, string m = "Vacuum") : ServiceRobot(n, y, loc, wifi) {
		tankCapacity = tank;
		mode = m;
	}

	void clean() {
		cout << name << " pochistva pod v rejim: " << mode << endl;
	}

	void refillTank(double liters) {
		tankCapacity += liters;
		cout << name << ": rezervoarut e dopulnen. => Sega: " << tankCapacity << " l." << endl;
	}

	void printInfo() {
		cout << "--- CleaningRobot (Naslednik na ServiceRobot) ---" << endl;
		cout << "Ime: " << name << endl;
		cout << "Godina: " << year << endl;
		cout << "Mestopolojenie: " << location << endl;
		cout << "WiFi: " << (hasWifi ? "da" : "ne") << endl;
		cout << "Rezervoar: " << tankCapacity << " l." << endl;
		cout << "Rejim: " << mode << endl;
		cout << "Naslednik: DisinfectionRobot" << endl;
	}
};

class ReceptionRobot : public ServiceRobot {
private:
	string language;
	int visitorCount;

public:
	ReceptionRobot() {
		language = "Bulgarian";
		visitorCount = 0;
	}

	ReceptionRobot(string n, int y = 2023, string loc = "Reception", bool wifi = true,
		string lang = "Bulgarian") : ServiceRobot(n, y, loc, wifi) {
		language = lang;
		visitorCount = 0;
	}

	void registerVisitor(string visitorName) {
		visitorCount++;
		cout << name << ": Registriram posetitel: " << visitorName
			<< " (obshto: " << visitorCount << ")" << endl;
	}

	void giveDirections(string destination) {
		cout << name << ": Za " << destination << " - minete napravo i zaviite nalqvo." << endl;
	}

	void printInfo() override {
		cout << "--- ReceptionRobot (Naslednik na ServiceRobot) ---" << endl;
		cout << "Ime: " << name << endl;
		cout << "Godina: " << year << endl;
		cout << "Mestopolojenie: " << location << endl;
		cout << "WiFi: " << (hasWifi ? "da" : "ne") << endl;
		cout << "Ezik: " << language << endl;
		cout << "Posetiteli dnes: " << visitorCount << endl;
	}
};

class WeldingRobot : public AssemblyRobot {
private:
	string weldType;
	int temperature;

public:
	WeldingRobot() {
		weldType = "MIG";
		temperature = 1500;
	}

	WeldingRobot(string n, int y = 2021, double load = 20.0, string m = "KUKA",
		int arms = 2, string line = "Line-W",
		string wt = "TIG", int temp = 1600) : AssemblyRobot(n, y, load, m, arms, line) {
		weldType = wt;
		temperature = temp;
	}

	void startWelding() {
		cout << name << " zapochva zavarqvane  tip: " << weldType
			<< " => Temperatura: " << temperature << " st." << endl;
	}

	void changeWeldType(string newType) {
		cout << name << ": smqna na tip: " << weldType << " --> " << newType << endl;
		weldType = newType;
	}

	void printInfo() {
		cout << "--- WeldingRobot (Naslednik na AssemblyRobot) ---" << endl;
		cout << "Ime: " << name << endl;
		cout << "Godina: " << year << endl;
		cout << "Proizvoditel: " << manufacturer << endl;
		cout << "Max tovar: " << maxLoad << " kg" << endl;
		cout << "Tip zavarqvane: " << weldType << endl;
		cout << "Temperatura: " << temperature << " st." << endl;
	}
};

class DisinfectionRobot : public CleaningRobot {
private:
	string disinfectant;
	bool uvLamp;

public:
	DisinfectionRobot() {
		disinfectant = "Etanol";
		uvLamp = false;
	}

	DisinfectionRobot(string n, int y = 2023, string loc = "Hospital", bool wifi = true,
		double tank = 10.0, string m = "Scrub",
		string dis = "H2O2", bool uv = true) : CleaningRobot(n, y, loc, wifi, tank, m) {
		disinfectant = dis;
		uvLamp = uv;
	}

	void activateUV() {
		uvLamp = true;
		cout << name << ": UV lampata e aktivirana." << endl;
	}

	void sprayDisinfectant() {
		cout << name << " pruskane s dezinfektant: " << disinfectant << endl;
	}

	void printInfo() {
		cout << "--- DisinfectionRobot (Naslednik na CleaningRobot) ---" << endl;
		cout << "Ime: " << name << endl;
		cout << "Godina: " << year << endl;
		cout << "Dezinfektant: " << disinfectant << endl;
		cout << "UV lampa: " << (uvLamp ? "vklyuchena" : "izklyuchena") << endl;
	}
};

int main() {

	Robot* robots[8];

	robots[0] = new IndustrialRobot("IR-200", 2018, 120.0, "KUKA");
	robots[1] = new PaintingRobot("PR-1", 2022, 15.0, "ABB", "red", 20.0);
	robots[2] = new AssemblyRobot("AR-7", 2019, 45.0, "Fanuc", 6, "Line-C");
	robots[3] = new WeldingRobot("WR-1", 2020, 25.0, "ABB", 4, "Line-W", "TIG", 1700);
	robots[4] = new ServiceRobot("SR-5", 2021, "Hotel Pliska", true);
	robots[5] = new ReceptionRobot("RR-1", 2023, "Mall Sofia", true, "English");
	robots[6] = new CleaningRobot("CR-3", 2022, "Mall Sofia", true, 8.0, "Mop");
	robots[7] = new DisinfectionRobot("DR-9", 2023, "MBAL Ruse", true, 12.0, "Scrub", "H2O2", true);

	for (int i = 0; i < 8; i++) {
		cout << endl;

		robots[i]->printInfo();
		cout << endl;

		if (dynamic_cast<DisinfectionRobot*>(robots[i])) {
			DisinfectionRobot* dr = dynamic_cast<DisinfectionRobot*>(robots[i]);
			dr->activateUV();
			dr->sprayDisinfectant();
		}
		else if (dynamic_cast<CleaningRobot*>(robots[i])) {
			CleaningRobot* cr = dynamic_cast<CleaningRobot*>(robots[i]);
			cr->clean();
			cr->refillTank(3.0);
		}
		else if (dynamic_cast<WeldingRobot*>(robots[i])) {
			WeldingRobot* wr = dynamic_cast<WeldingRobot*>(robots[i]);
			wr->startWelding();
			wr->changeWeldType("MIG");
		}
		else if (dynamic_cast<AssemblyRobot*>(robots[i])) {
			AssemblyRobot* ar = dynamic_cast<AssemblyRobot*>(robots[i]);
			ar->assemblePart("Gear Box");
			ar->changeLine("Line-B");
		}
		else if (dynamic_cast<PaintingRobot*>(robots[i])) {
			PaintingRobot* pr = dynamic_cast<PaintingRobot*>(robots[i]);
			pr->paintSurface("Car Door");
			pr->changeColor("blue");
		}
		else if (dynamic_cast<ReceptionRobot*>(robots[i])) {
			ReceptionRobot* rr = dynamic_cast<ReceptionRobot*>(robots[i]);
			rr->registerVisitor("Ivan");
			rr->giveDirections("Conference Room");
		}
		else if (dynamic_cast<ServiceRobot*>(robots[i])) {
			ServiceRobot* sr = dynamic_cast<ServiceRobot*>(robots[i]);
			sr->greet("Georgi");
			sr->moveTo("Reception");
		}
		else if (dynamic_cast<IndustrialRobot*>(robots[i])) {
			IndustrialRobot* ir = dynamic_cast<IndustrialRobot*>(robots[i]);
			ir->liftObject(80.0);
			ir->performTask();
		}

		cout << "----------------------------------------" << endl;
	}

	for (int i = 0; i < 8; i++) {
		delete robots[i];
	}

	return 0;
}