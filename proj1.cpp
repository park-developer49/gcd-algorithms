/*PROJECT 1*/
#include <iostream>

using namespace std;

//function prototypes
void euclidAlgorithm(int, int);
void integerCheck(int, int);
void middleSchool(int, int);
void findPair(int, int, int&, int&, int);
bool findPrime(int);

/*Main function: it takes inputs from the terminal and uses them to run the algorithm determined by the last input. 
The middle two will be converted to int varaiables to be used to find the gcd of those two numbers. 
count stores the number of inputs from the command prompt and inp[] stores each input at one place in the c-string, 
in the order that it was typed in*/
int main(int count, char* inp[])
{
    //if both of the middle two inputs are 0, then none of the functions need to be entered. The gcd is undefined
    if(stoi(inp[1]) == 0 && stoi(inp[2]) == 0)
        cout << "gcd(0,0) = undefined\n";
    //This statement is entered if at least one of the middle two inputs is nonzero
    else
    {
        //if the last input is 1, the euclid algorithm is ran using the middle two numbers 
        if(stoi(inp[3]) == 1)
            euclidAlgorithm(stoi(inp[1]), stoi(inp[2]));

        //if the last input is 2, the integer check algorithm is ran using the middle two numbers
        else if(stoi(inp[3]) == 2)
            integerCheck(stoi(inp[1]), stoi(inp[2]));

        //if the last input is 3, the middle school procedure is ran using the middle two numbers
        else if(stoi(inp[3]) == 3)
            middleSchool(stoi(inp[1]), stoi(inp[2]));
    }
    
    return 0;
}

/*This function takes inputs m and n and runs the exteded Euclid algorithm. 
It prints the gcd and integers x and y that satisfy mx + ny = d*/
void euclidAlgorithm(int m, int n)
{
    //variables
    int x = 0;
    int y = 0;
    int d = 0;
    int temp = 0;
    int m2 = m;
    int n2 = n;

    //check if either of the numbers are 0
    if(m != 0 && n != 0)
    {
        //this is the Euclid algorithm. The while loop finds the gcd
        while((m2 % n2) != 0)
        {
            temp = n2;
            n2 = m2 % n2;
            m2 = temp;
        }
        //set the gcd
        d = n2;
    }
    //if either of the numbers is zero, this statement is entered instead
    else if(m == 0 || n == 0)
    {
        //if m is 0, the gcd will be n and vice versa
        if(m == 0)
            d = n;
        else
            d = m;
    }
    //gcd can't be negative, the least gcd is always 1. This fixes the gcd if the second else if is entered
    if(d < 0)
        d = abs(d);

    cout << "gcd(" << m << "," << n << ") = " << d << "\n"; 

    //call the findPair function to find values for x and y
    findPair(m, n, x, y, d);

    cout << m << "*" << x << " + " << n << "*" << y << " = " << d << "\n";
}

/*This function takes inputs m and n and runs the integer check algorithm. It prints the gcd of the two parameters*/
void integerCheck(int m, int n)
{
    //variables
    int t = abs(n);
    int lg = n;

    //lg is used in the for loop to determine the number of iterations
    if(abs(m) > abs(n))
        lg = m;

    //if one of the inputs is 0, then the other number will be the gcd
    if(m == 0)
    {
        //set the gcd, print it and exit the function
        t = abs(n);
        cout << "gcd(" << m << "," << n << ") = " << t << "\n";
        return;
    }
    if(n == 0)
    {
        //set the gcd, print it and exit the function
        t = abs(m);
        cout << "gcd(" << m << "," << n << ") = " << t << "\n";
        return;
    }

    //loops through the integers up to the larger number until a gcd is found
    for(int i = 0; i < abs(lg); i++)
    {
        //a divisor for m is found
        if(m % t == 0)
        {
            //a divisor for n is found, and so is the gcd
            if(n % t == 0)
            {
                //print the gcd and exit the function
                cout << "gcd(" << m << "," << n << ") = " << t << "\n";
                return;
            }
        }
            //t is decremented until it becomes the gcd
            t = t - 1;
    }
}

/*This function takes inputs m and n and runs the midle school procedure. It prints the gcd of the two parameters*/
void middleSchool(int m, int n)
{
    //since m and n will be changed, this print statement needs to go here
    cout << "gcd(" << m << "," << n << ") = ";

    //variables
    int p = 2;
    int gcd = 1;
    float fM = m;
    float fN = n;

    //if either of the inputs is 0, then the other number will be the gcd
    if(m == 0 || n == 0)
    {
        if(m == 0)
            cout << abs(n) << "\n";    
        else
            cout << abs(m) << "\n";
        return;
    }

    //this statement is needed for the case that one or both of the inputs is prime
    if(findPrime(m) || findPrime(n))
    {
        //check if m is prime
        if(findPrime(m))
        {
            //check if m divides n or n divides m
            if((m % n) == 0 || (n % m) == 0)
            {
                //if so, m is the gcd
                cout << m << "\n";
                return;
            }
            //if neither of the inputs divides the other, the gcd is 1
            else
            {
                cout << "1\n";
                return;
            }
        }
        //n is prime
        else           
        { 
            //check if m divides n or n divides m
            if((m % n) == 0 || (n % m) == 0)
            {
                //if so, n is the gcd
                cout << n << "\n";
                return;
            }
            //if neither of the inputs divides the other, the gcd is 1
            else
            {
                cout << "1\n";
                return;
            }
        }
    }

    //this is the main loop for finding the gcd. It runs until both m and n are not prime.
    while(!findPrime(m) && !findPrime(n))
    {
        //check if p is a prime number and if it divides both m and n
        if(findPrime(p) && ((m / p) - (fM / p) == 0) && ((n / p) - (fN / p) == 0))
        {
            //divide m by p and set fM to m
            m = m / p;
            fM = m;
            //divide n by p and set fN to n
            n = n / p;
            fN = n;
            //since p divides both m and n, it is a common prime factor and gets mutiplied by the gcd
            gcd = gcd * p;
        }
        //if p doesn't meet the above conditions, it gets incremented
        else
            p = p + 1;

        //this statement is for the case that both numbers are 1, since it isn't prime and will cause the loop to execute infinitely
        if(p > abs(m) && p > abs(n))
        {
            cout << gcd << "\n";
            return;
        }
    }

    cout << gcd << "\n";
}


/*Helper Functions*/

/*Helper function for euclidAlgorithm. It takes m and n from the user, the calculated gcd, and 
passes x and y by reference to find the values such that mx + ny = d*/
void findPair(int m, int n, int& x, int& y, int d)
{
    //this statement is entered if both m and n are positive
    if(m > 0 && n > 0)
    {
        //calculates values x and y such that mx + ny = d
        while((m*x + n*y) != d)
        {
            //if the sum is greater than d, decrement y
            if((m*x + n*y) > d)
                y = y - 1;
            //if the sum is less than d, increment x
            else if((m*x + n*y) < d)
                x = x + 1;
        }
    }
    //if either m or n is 0, this statement is entered
    else if(m == 0 || n == 0)
    {
        //if m is zero, then y is n / d and x is kept as 0
        if(m == 0)
            y = n / d;
        //if n is zero, then x is n / d and y is kept as 0
        if(n == 0)
            x = n / d;
    }
    //this statement is entered if one or both of m and n is negative
    else
    {
        //calculates values x and y such that mx + ny = d
        if(m > 0)
        {
            while((m*x + n*y) != d)
            {
                //if the sum is less than d, increment y
                if((m*x + n*y) > d)
                    y = y + 1;
                //if the sum is less than d, increment x
                else if((m*x + n*y) < d)
                    x = x + 1;
            }
        }
        else if(n > 0)
        {
            while((m*x + n*y) != d)
            {
                //if the sum is less than d, increment y
                if((m*x + n*y) < d)
                    y = y + 1;
                //if the sum is less than d, increment x
                else if((m*x + n*y) > d)
                    x = x + 1;
            }
        }
        else
        {
            while((m*x + n*y) != d)
            {
                //if the sum is less than d, increment y
                if((m*x + n*y) > d)
                    y = y + 1;
                //if the sum is less than d, increment x
                else if((m*x + n*y) < d)
                    x = x - 1;
            }
        }
    }
}

/*Helper function for middleSchool. It takes an integer as a parameter 
and returns if it is true if the number is prime. If not, it returns false*/
bool findPrime(int candidate)
{
    //variables
    float counter = 1;
    float resultAlpha = 0;
    int resultBeta = 0;
    int numDivisors = 0;

    //loops through integers up to the number passed as a parameter
    for(int i = 0; i < candidate; i++)
    {
        //these are used to check if counter divides candidate
        resultAlpha = candidate / counter;
        resultBeta = candidate / counter;

        //if counter divides candidate, numDivisors is incremented
        if(resultAlpha - resultBeta == 0)   
            numDivisors = numDivisors + 1;
    
        //increment counter
        counter = counter + 1;
    }

    //if there were 2 divisors, the number is prime and true is returned
    if(numDivisors == 2)
        return true;

    //otherwise, false is returned
    return false;
}