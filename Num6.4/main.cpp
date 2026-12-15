// Task 6 part 4: a template container with its own iterator.
// The iterator walks the container by the "nearest neighbour" rule and
// the distance between objects is found with the minus operator.
// First the container is shown on numbers, then on the ship data.
#include <iostream>
#include <fstream>
#include "MyContainer.h"
#include "ShipData.h"

using namespace std;

int main()
{
    // 1. demonstration on a built-in type (numbers)
    MyContainer<double> numbers;
    numbers.add(24.5);
    numbers.add(78.2);
    numbers.add(12.9);
    numbers.add(55.0);
    numbers.add(91.3);
    numbers.add(33.7);
    numbers.add(67.4);
    numbers.add(5.8);
    numbers.add(82.1);
    numbers.add(46.6);

    cout << "All numbers:" << endl;
    numbers.info();
    cout << endl;

    // demonstration of the remove() function
    numbers.remove(2);
    cout << "After numbers.remove(2):" << endl;
    numbers.info();
    cout << endl;

    // the iterator goes from the first element to the nearest one
    MyContainer<double>::iterator it = numbers.begin();
    MyContainer<double>::iterator stop = numbers.end();
    double prev = *it;
    cout << "Nearest neighbour sequence:" << endl;
    cout << prev << endl;
    ++it;
    while (it != stop) {
        cout << " -> " << *it << "   distance: " << getDiff(prev, *it) << endl;
        prev = *it;
        ++it;
    }
    cout << endl;

    // 2. demonstration on the ship data from the file
    ifstream fin("data/Task6_Part4_data.txt");
    MyContainer<ShipData> ships;
    ShipData s;
    while (fin >> s.id >> s.lat >> s.lon >> s.speed >> s.course) {
        ships.add(s);
    }
    fin.close();

    cout << "Ships in the container: " << ships.getSize() << endl;

    // the same walk over the ships, written to the console and to the file
    ofstream out("Task6_Part4_result.txt");
    out << "Nearest neighbour sequence of the ships:" << endl;
    MyContainer<ShipData>::iterator sit = ships.begin();
    MyContainer<ShipData>::iterator sstop = ships.end();
    ShipData pprev = *sit;
    cout << "Nearest neighbour sequence of the ships:" << endl;
    cout << pprev.id << "  " << pprev.lat << "  " << pprev.lon << "  "
         << pprev.speed << "  " << pprev.course << endl;
    out << pprev.id << "  " << pprev.lat << "  " << pprev.lon << "  "
        << pprev.speed << "  " << pprev.course << endl;
    ++sit;
    while (sit != sstop) {
        ShipData cur = *sit;
        float d = getDiff(pprev, cur);
        cout << " -> " << cur.id << "  " << cur.lat << "  " << cur.lon << "  "
             << cur.speed << "  " << cur.course << "   distance: " << d << " km" << endl;
        out << " -> " << cur.id << "  " << cur.lat << "  " << cur.lon << "  "
            << cur.speed << "  " << cur.course << "   distance: " << d << " km" << endl;
        pprev = cur;
        ++sit;
    }
    out.close();

    return 0;
}
