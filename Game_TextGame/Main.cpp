#include<iostream>
#include<string>
#include<random>
#include<cassert>

static std::random_device rd;
static std::mt19937 mt(rd());

class Creature
{
protected:
	std::string m_name;
	char m_symbol;
	int m_health, m_damage, m_gold;

public:
	Creature(const std::string& name = "", const char symbol = ' ', const int health = 0, const int damage = 0, const int gold = 0)
		:m_name{ name }, m_symbol(symbol), m_health(health), m_damage(damage), m_gold(gold) {
	}

	const std::string& getName()const { return m_name; }
	char getSymbol()const { return m_symbol; }
	int getHealth()const { return m_health; }
	int getDamage()const { return m_damage; }
	int getGold()const { return m_gold; }

	void reduceHealth(const int value) { m_health -= value; }
	bool isDead()const { return m_health <= 0; }
	void addGold(const int value) { m_gold += value; }
};

class Player :public Creature
{
	int m_level;

public:
	Player(const std::string& name)
		:Creature(name, '@'), m_level(0)
	{
		newGame();
	}

	void newGame()
	{
		m_health = 10;
		m_damage = 1;
		m_gold = 0;
		m_level = 1;
	}

	void levelUp() { ++m_level; ++m_damage; }
	int getLevel()const { return m_level; }
	bool hasWon()const { return m_level >= 20; }
};

class Monster :public Creature
{
public:
	enum Type { Dragon, Orc, Slime, Type_MAX };

	Monster(const Monster::Type type)
		:Creature()
	{
		switch (type)
		{
		case Type::Dragon:
		{
			m_name = "dragon";
			m_symbol = 'D';
			m_health = 20;
			m_damage = 4;
			m_gold = 100;
			break;
		}
		case Type::Orc:
		{
			m_name = "orc";
			m_symbol = 'o';
			m_health = 4;
			m_damage = 2;
			m_gold = 25;
			break;
		}
		case Type::Slime:
		{
			m_name = "slime";
			m_symbol = 's';
			m_health = 1;
			m_damage = 1;
			m_gold = 10;
			break;
		}
		}
	}

	static Monster getRandomMonster()
	{
		return Monster(static_cast<Type>(mt() % Type_MAX));
	}
};

bool isSuccessRun() { return mt() % 3; }

int main()
{
	std::cout << "Enter your name: ";
	std::string name;
	std::getline(std::cin, name);
	Player player(name);
	std::cout << "Welcome, " << player.getName() << "!\n";

	const char RUN('r'), FIGHT('f');

	while (true)
	{
		Monster monster{ Monster::getRandomMonster() };

		std::cout << "You have encountered a " << monster.getName() << " (" << monster.getSymbol() << ").\n";

		char action;
		do
		{
			std::cout << "(r)un or (f)ight: ";
			std::cin >> action;

			switch (action)
			{
			case(RUN):
			{
				if (isSuccessRun())
				{
					std::cout << "You successfully run.\n";
					break;
				}
				else
				{
					std::cout << "You don\'t run, monster hit you!\n";
					player.reduceHealth(monster.getDamage());
				}

				break;
			}
			case FIGHT:
			{
				std::cout << "You hit the " << monster.getName() << " for " << player.getDamage() << " damage.\n"
					<< "The " << monster.getName() << " hit you for " << monster.getDamage() << " damage.\n";

				break;
			}
			default:
				assert(true && "Error in action switch, default variant!");
			}

			if (player.isDead()) break;

			std::cout << "Your health is " << player.getHealth() << '\n'
				<< monster.getName() << " health is " << monster.getHealth() << '\n';

		} while (action == FIGHT);

		if (player.isDead() || player.getLevel() == 20)
		{
			if (player.isDead())
			{
				std::cout << "You dead, " << monster.getName() << " kill you, " << "you has " << player.getLevel() << " level, and have " << player.getGold() << " gold.\n";
			}

			if (player.getLevel() == 20)
			{
				std::cout << "You won! You have " << player.getLevel() << " level, you strongest warrior! You have " << player.getGold() << " gold.\n";
			}

			std::cout << "Do you want to play again? (y/n): ";
			char answer;
			std::cin >> answer;
			if (answer == 'n') break;
		}


	}



	return 0;
}