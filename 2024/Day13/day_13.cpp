#include "../../Basic/base.cpp"
using namespace std;

// 91649162972270

long
getSum(vector<string> & input, bool verbose = false)
{
    /*
    A(3): X->m, Y->n
    B(1): X->q, Y->p
    T   : <i,j>

    A := <m, n>
    B := <q, p>
    
    T = <i,j> = aA + bB = a<m, n> + b<q, p> = <am+bq, an+bp>
    i == am + bq
    j == an + bp

    a = (j-bp)/n

    i = (j-bp)m/n + bq
      = jm/n - (pm/n)b + (q)b
      = jm/n + (q - pm/n)b
    b = [i - jm/n] / [q - pm/n]
      = [in - jm] / [qn - pm]
    
    */
    long sum = 0;
    long Na = 3;
    long Nb = 1;

    long double addon = 10000000000000;

    for (int set_i=0; set_i <= input.size()/4; set_i++)
    {
        int line0 = set_i*4;
        vector<string> buttonA = splitString(splitString(input[line0], ':')[1], ',');
        vector<string> buttonB = splitString(splitString(input[line0+1], ':')[1], ',');
        vector<string> target = splitString(splitString(input[line0+2], ':')[1], ',');
        
        long double m = stof(splitString(buttonA[0], '+')[1]);
        long double n = stof(splitString(buttonA[1], '+')[1]);
        long double q = stof(splitString(buttonB[0], '+')[1]);
        long double p = stof(splitString(buttonB[1], '+')[1]);

        long double Tx = stof(splitString(target[0], '=')[1]) + addon;
        long double Ty = stof(splitString(target[1], '=')[1]) + addon;

        long double numeratorB = Tx - (m * Ty / n);
        long double denominatorB = q - (m * p / n);
        long double B = numeratorB / denominatorB;
        long double A = (Ty - (B * p)) / n;
        
        cout << "Set " << set_i+1 << endl;
        cout << "  A: " << A << " | B: " << B << endl;
        if (verbose)
        {
            cout << "  m    = " << m << endl;
            cout << "  q    = " << q << endl;
            cout << "  n    = " << n << endl;
            cout << "  p    = " << p << endl;
            cout << "  Tx   = " << Tx << endl;
            cout << "  Ty   = " << Ty << endl;
            cout << "  numB = " << numeratorB << endl;
            cout << "  denB = " << denominatorB << endl;
            
        }

        float tol = 0.001;

        if ((withinTolerance(A, round(A), tol)) and (withinTolerance(B, round(B), tol)))
        {
            sum += (Na * roundl(A)) + (Nb * roundl(B));
            cout << "  Tokens : " << (Na * roundl(A)) + (Nb * roundl(B)) << endl;
        }
    }
    return sum;
}


long part1(vector<string> & input_vector)
{
    
    long sum = getSum(input_vector, false);
    return sum;
}

int part2(vector<string> & input_vector)
{

    return 0;
}

int main()
{
    auto start = chrono::high_resolution_clock::now();
    string input_filepath = "input.txt";
    // string input_filepath = "input_simple.txt";

    vector<string> input_vector = loadInputFile(input_filepath);

    long solution = part1(input_vector);
    // int solution = part2(input_vector);

    cout << "Solution: " << solution << endl;

    auto end = chrono::high_resolution_clock::now();;
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "DURATION: " << duration.count() << " [ms]" << endl;

    return 0;
}