#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <stdexcept>
#include <windows.h>

using namespace std;

class Card
{
private:
    string name;
    int cost;
    int power;

public:
    Card(const string& name, int cost, int power) : name(name), cost(cost), power(power)
    {
    }

    string getName() const { return name; }
    int getCost() const { return cost; }
    int getPower() const { return power; }

    void print() const
    {
        cout << name << " (" << cost << "/" << power << ")" << endl;
    }
};

class Deck
{
private:
    vector<Card> cards;

public:
    Deck(vector<Card> cards) : cards(move(cards))
    {
    }

    size_t size() const
    {
        return cards.size();
    }

    Card draw()
    {
        if (cards.empty())
        {
            throw out_of_range("Колода порожня");
        }

        Card card = cards.back();
        cards.pop_back();
        return card;
    }

    void putOnBottom(const Card& card)
    {
        cards.insert(cards.begin(), card);
    }

    void insertAt(size_t position, const Card& card)
    {
        if (position > cards.size())
        {
            throw out_of_range("Немає такої позиції");
        }

        cards.insert(cards.begin() + position, card);
    }

    int removeExpensive(int maxCost)
    {
        int removed = 0;
        auto it = cards.begin();

        while (it != cards.end())
        {
            if (it->getCost() > maxCost)
            {
                cout << "Вилучено: " << it->getName() << " (" << it->getCost() << ")" << endl;
                it = cards.erase(it);   // erase повертає ітератор на наступний елемент
                removed++;
            }
            else
            {
                ++it;
            }
        }

        return removed;
    }

    void print() const
    {
        for (auto it = cards.rbegin(); it != cards.rend(); ++it)
        {
            it->print();
        }
    }
};

int main()
{
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    vector<Card> starter = {
        Card("Гоблін", 1, 2),
        Card("Дракон", 8, 9),
        Card("Лучник", 2, 3),
        Card("Велетень", 7, 8),
        Card("Лицар", 4, 5),
        Card("Маг", 3, 4)
    };

    Deck deck(move(starter));
    cout << "Залишилось у starter: " << starter.size() << endl;

    cout << "\nКолода:" << endl;
    deck.print();

    vector<Card> hand;
    hand.push_back(deck.draw());
    hand.push_back(deck.draw());

    cout << "\nРука:" << endl;
    for (const Card& card : hand)
    {
        card.print();
    }

    cout << "\nКолода:" << endl;
    deck.print();

    deck.putOnBottom(Card("Фенікс", 5, 4));
    deck.insertAt(2, Card("Капкан", 2, 0));

    cout << "\nПісля ефектів:" << endl;
    deck.print();

    cout << "\nПравило арени:" << endl;
    int removed = deck.removeExpensive(5);
    cout << "Всього вилучено: " << removed << endl;

    cout << "\nКолода:" << endl;
    deck.print();

    while (deck.size() > 0)
    {
        hand.push_back(deck.draw());
    }

    cout << "\nРука:" << endl;
    for (const Card& card : hand)
    {
        card.print();
    }

    cout << endl;

    try
    {
        deck.draw();
    }
    catch (const out_of_range& e)
    {
        cout << "Помилка: " << e.what() << endl;
    }

    try
    {
        deck.insertAt(10, Card("Привид", 1, 1));
    }
    catch (const out_of_range& e)
    {
        cout << "Помилка: " << e.what() << endl;
    }

    return 0;
}

/*
  ВІДПОВІДІ НА ЧАСТИНУ «ПОЯСНИ»

  1. Параметр по значению даёт вызывающему выбор: передать копию или отдать вектор через move.
     С move вектор не копируется: новый вектор просто забирает внутренний буфер, и карты
     не копируются. Внутри конструктора move нужен ещё раз, чтобы переложить параметр
     в поле, а не копировать его второй раз.
     Если в main передать starter без move, он скопируется в параметр (все карты копируются),
     а сам starter останется нетронутым: в нём по-прежнему 6 карт, а не 0.

  2. Вставка и удаление в конце вектора (push_back, pop_back) быстрые и не трогают остальные
     элементы. Брать карту с верха приходится чаще всего, поэтому верх колоды — конец вектора.
     При вставке в начало (и в середину) все элементы правее сдвигаются на одну позицию,
     это O(n). Поэтому putOnBottom и insertAt дороже, чем draw.

  3. После erase итераторы на удалённый элемент и правее становятся недействительными: элементы
     сдвигаются. Поэтому ++it после erase — это UB. Даже если бы это сработало, ++it
     пропустил бы элемент, который сдвинулся на место удалённого. erase возвращает действительный
     итератор на элемент, следующий за удалённым, его и записывают в it. ++it делается только
     тогда, когда ничего не удалили.

  4. end() указывает не на последний элемент, а на позицию за последним. Это маркер конца
     диапазона, его нельзя разыменовывать. Последний элемент — end() - 1 или back().
     rbegin() указывает на последний элемент вектора (верх колоды), rend() — на позицию перед
     первым, а ++ у реверсного итератора идёт к началу вектора. Поэтому цикл от rbegin до rend
     выводит колоду от верха до низа без индексов и без переворачивания вектора.
*/