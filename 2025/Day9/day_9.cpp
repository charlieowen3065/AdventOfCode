#include "../../Basic/base.cpp"
using namespace std;

vector<Point>
get_red_tile_points(vector<string> & input_vector)
{
    vector<Point> tiles;

    for (string str : input_vector)
    {
        vector<int> coords = splitIntString(str, ',');
        tiles.emplace_back((double)coords[0], (double)coords[1]);
    }

    return tiles;
}

vector<Point>
get_green_tile_points(vector<Point>& red_tiles)
{
}

long
get_area(Point tile_a, Point tile_b)
{
    double L = abs(tile_a.x() - tile_b.x()) + 1.0;
    double W = abs(tile_a.y() - tile_b.y()) + 1.0;
    return (long)round(L * W);
}

bool
points_make_valid_box_BAD(Point tile_a, Point tile_b, vector<Point>& red_tiles)
{
    Point tile_c = Point(tile_a.x(), tile_b.y());
    Point tile_d = Point(tile_b.x(), tile_a.y());

    bool c_in_list = false;
    bool d_in_list = false;

    for (Point tile_i : red_tiles)
    {
        if (tile_i == tile_c)
        {
            c_in_list = true;
        }
        if (tile_i == tile_d)
        {
            d_in_list = true;
        }
        if (c_in_list && d_in_list)
            break;
    }

    cout << endl;
    cout << "POINT A("<< tile_a.x() << ", "<< tile_a.y() <<") || POINT B("<< tile_b.x() << ", "<< tile_b.y() <<")" << endl;
    cout << "    C("<< tile_c.x() << ", "<< tile_c.y() <<"): " << c_in_list << endl;
    cout << "    D("<< tile_d.x() << ", "<< tile_d.y() <<"): " << d_in_list << endl;
    cout << "    AREA: " << get_area(tile_a, tile_b) << endl;

    return (c_in_list && d_in_list);
}

pair<string, long>
get_direction(Point& tile_a, Point& tile_b)
{
    if (round(tile_b.x()-tile_a.x()) > 0)
        return make_pair("+x", (long)(round(tile_b.x()-tile_a.x())));
    else if (round(tile_b.x()-tile_a.x()) < 0)
        return make_pair("-x", (long)(round(tile_a.x()-tile_b.x())));

    if (round(tile_b.y()-tile_a.y()) > 0)
        return make_pair("+y", (long)(round(tile_b.y()-tile_a.y())));
    else if (round(tile_b.y()-tile_a.y()) < 0)
        return make_pair("-y", (long)(round(tile_a.y()-tile_b.y())));
}

vector<Point>
get_border_tiles(vector<Point>& red_tiles)
{
    vector<Point> border_tiles;

    int n_red = red_tiles.size();
    pair<string, long> dir;
    for (int i=0; i<n_red-1; i++)
    {
        border_tiles.push_back(red_tiles[i]);
        dir = get_direction(red_tiles[i], red_tiles[i+1]);

        if (dir.first == "+x")
            for (int xi=1; xi<dir.second; xi++)
                border_tiles.emplace_back(red_tiles[i].x()+xi, red_tiles[i].y());
        else if (dir.first == "-x")
            for (int xi=1; xi<dir.second; xi++)
                border_tiles.emplace_back(red_tiles[i].x()-xi, red_tiles[i].y());
        else if (dir.first == "+y")
            for (int yi=1; yi<dir.second; yi++)
                border_tiles.emplace_back(red_tiles[i].x(), red_tiles[i].y()+yi);
        else if (dir.first == "-y")
            for (int yi=1; yi<dir.second; yi++)
                border_tiles.emplace_back(red_tiles[i].x(), red_tiles[i].y()-yi);
    }

    border_tiles.push_back(red_tiles[n_red-1]);
    dir = get_direction(red_tiles[n_red-1], red_tiles[0]);

    if (dir.first == "+x")
        for (int xi=1; xi<dir.second; xi++)
            border_tiles.emplace_back(red_tiles[n_red-1].x()+xi, red_tiles[n_red-1].y());
    else if (dir.first == "-x")
        for (int xi=1; xi<dir.second; xi++)
            border_tiles.emplace_back(red_tiles[n_red-1].x()-xi, red_tiles[n_red-1].y());
    else if (dir.first == "+y")
        for (int yi=1; yi<dir.second; yi++)
            border_tiles.emplace_back(red_tiles[n_red-1].x(), red_tiles[n_red-1].y()+yi);
    else if (dir.first == "-y")
        for (int yi=1; yi<dir.second; yi++)
            border_tiles.emplace_back(red_tiles[n_red-1].x(), red_tiles[n_red-1].y()-yi);

    return border_tiles;
}

bool
valid_point_in_system(Point tile, vector<Point>& red_tiles)
{
}

bool
points_make_valid_box(Point tile_a, Point tile_b, vector<Point>& red_tiles)
{
    Point tile_c = Point(tile_a.x(), tile_b.y());
    Point tile_d = Point(tile_b.x(), tile_a.y());

    return (valid_point_in_system(tile_c, red_tiles) && (valid_point_in_system(tile_d, red_tiles)));
}


long
part1(vector<string> & input_vector)
{
    long area = 0;

    vector<Point> tiles = get_red_tile_points(input_vector);
    int n_tiles = tiles.size();

    long new_area;
    for (int i=0; i<n_tiles; i++)
    {
        for (int j=i+1; j<n_tiles; j++)
        {
            new_area = get_area(tiles[i], tiles[j]);
            if (new_area > area)
                area = new_area;
        }
    }

    return area;
}

long
part2(vector<string> & input_vector)
{
    long area = 0;

    vector<Point> red_tiles = get_red_tile_points(input_vector);
    int n_tiles = red_tiles.size();

    long new_area;
    for (int i=0; i<n_tiles; i++)
    {
        for (int j=i+1; j<n_tiles; j++)
        {
            if (points_make_valid_box(red_tiles[i], red_tiles[j], red_tiles))
            {
                new_area = get_area(red_tiles[i], red_tiles[j]);
                if (new_area > area)
                    area = new_area;
            }
        }
    }

    return area;
}

int
main()
{
    auto start = chrono::high_resolution_clock::now();
    // string input_filepath = "input.txt";
    string input_filepath = "input_simple.txt";

    vector<string> input_vector = loadInputFile(input_filepath);

    // long solution = part1(input_vector);
    long solution = part2(input_vector);

    cout << "Solution: " << solution << endl;

    auto end = chrono::high_resolution_clock::now();;
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "DURATION: " << duration.count() << " [ms]" << endl;

    return 0;
}