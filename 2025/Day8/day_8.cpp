#include "../../Basic/base.cpp"
using namespace std;

class Circuit
{
public:
    Circuit() {}

    Circuit(int box_id_1, int box_id_2)
    {
        _junction_box_ids.push_back(box_id_1);
        _junction_box_ids.push_back(box_id_2);
    }

    void
    add_junction_box(int box_id) { _junction_box_ids.push_back(box_id); }

    bool
    has_junction(int box_id)
    {
        auto it = find(_junction_box_ids.begin(), _junction_box_ids.end(), box_id);
        return it != _junction_box_ids.end();
    }

    int
    length() { return _junction_box_ids.size(); }

    vector<int>
    junctions() { return _junction_box_ids; }

    void
    do_sort()
    { sort(_junction_box_ids.begin(), _junction_box_ids.end()); }

private:
    vector<int> _junction_box_ids;
};

// Sort functions
bool
sort_by_length(tuple<int, int, double> a, tuple<int, int, double> b)
{
    return get<2>(a) < get<2>(b);
}

bool
sort_by_first_index(tuple<int, int, double> a, tuple<int, int, double> b)
{
    return get<0>(a) < get<0>(b);
}

bool
sort_by_circuit_length(Circuit a, Circuit b)
{
    return a.length() > b.length();
}

vector<Point>
get_all_box_points(vector<string> & input_vector)
{
    vector<Point> box_points;

    vector<int> points_i;
    for (string str : input_vector)
    {
        points_i = splitIntString(str, ',');
        box_points.emplace_back((double)points_i[0],
                                (double)points_i[1],
                                (double)points_i[2]);
    }

    return box_points;
}

vector<tuple<int, int, double>>
get_all_distances_for_box_i(int index, vector<Point>& box_points)
{
    vector<tuple<int, int, double>> distances;
    double length_temp;

    int n_boxes = box_points.size();

    for (int i=index+1; i<n_boxes; i++)
    {
        if (i == index)
            continue;

        distances.push_back(
            make_tuple(
                index,
                i,
                box_points[index].get_vector_to_point(box_points[i]).length()
            )
        );
    }

    return distances;
}

vector<tuple<int, int, double>>
get_shortest_n_distances(vector<tuple<int, int, double>>& box_distances, int n)
{
    sort(box_distances.begin(), box_distances.end(), sort_by_length);

    vector<tuple<int, int, double>> shortest_distances;

    for (int i=0; i<n; i++)
    {
        shortest_distances.push_back(box_distances[i]);
    }

    return shortest_distances;
}

vector<Circuit>
build_circuits(vector<tuple<int, int, double>> junctions)
{
    vector<Circuit> circuits;

    sort(junctions.begin(), junctions.end(), sort_by_first_index);

    int from_id;
    int to_id;

    bool add_new_circuit;
    for (tuple<int, int, double> junction_i : junctions)
    {
        from_id = get<0>(junction_i);
        to_id = get<1>(junction_i);

        add_new_circuit = true;

        for (Circuit& circuit_i : circuits)
        {
            if (circuit_i.has_junction(from_id) && !circuit_i.has_junction(to_id))
            {
                circuit_i.add_junction_box(to_id);
                add_new_circuit = false;
                break;
            }
            else if (circuit_i.has_junction(to_id) && !circuit_i.has_junction(from_id))
            {
                circuit_i.add_junction_box(from_id);
                add_new_circuit = false;
                break;
            }
        }

        if (add_new_circuit)
        {
            circuits.emplace_back(from_id, to_id);
        }
    }

    return circuits;
}

int
part1(vector<string> & input_vector)
{
    int sum = 0;

    vector<Point> box_points = get_all_box_points(input_vector);
    int n_boxes = box_points.size();

    vector<tuple<int, int, double>> box_distances;
    vector<tuple<int, int, double>> box_i_distances;
    for (int i=0; i<n_boxes; i++)
    {
        box_i_distances = get_all_distances_for_box_i(i, box_points);
        box_distances.insert(box_distances.end(),
                             box_i_distances.begin(),
                             box_i_distances.end());
    }

    vector<tuple<int, int, double>> shortest = get_shortest_n_distances(box_distances, 1000);

    vector<Circuit> circuits = build_circuits(shortest);

    sort(circuits.begin(), circuits.end(), sort_by_circuit_length);

    sum = 1;
    for (int i=0; i<3; i++)
    {
        circuits[i].do_sort();
        // cout << circuits[i].length() << endl;
        cout << setw(4) << i << " [" << setw(2) << circuits[i].length() << "]: ";
        for (int i : circuits[i].junctions())
            cout << i << ", ";
        cout << endl;
        sum *= circuits[i].length();
    }

    return sum;
}

int
part2(vector<string> & input_vector)
{
    int sum = 0;



    return sum;
}

int
main()
{
    auto start = chrono::high_resolution_clock::now();
    string input_filepath = "input.txt";
    // string input_filepath = "input_simple.txt";

    vector<string> input_vector = loadInputFile(input_filepath);

    int solution = part1(input_vector);
    // int solution = part2(input_vector);

    cout << "Solution: " << solution << endl;

    auto end = chrono::high_resolution_clock::now();;
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "DURATION: " << duration.count() << " [ms]" << endl;

    return 0;
}