#include <iostream>
#include <iterator>
#include <vector>

#include <fstream>
#include <map>
#include <sstream>
#include <string>
#include <map>

#define FEATURE_DIM  10
#define FRAME_COUNT  10

//https://www.techiedelight.com/convert-map-vector-key-value-pairs-cpp/

// data base of file is read from file system, and inout segment is given as command line argunets.

using namespace std;


   // APPLICATION , with all eco system, buffers, maps, files, trroble shoolting and else/ // c++11+14
   //opennCV  + ESSENTAI ---> C++11
   //[ffmge] --> all codecs + muxers + resolutions + formate conversions //C++99
   //[ hal]
 
#if 0
 for (auto itr = mps.begin(); itr != mps.end(); ++itr) { 
		   cout << itr->first;

		   // Displaying the 2D vector 
		   for (int i = 0; i < itr->second.size(); i++) { 
			   for (int j = 0; j < itr->second[i].size(); j++) 
				   cout << itr->second[i][j] << " "; 
				   cout << endl; 
                    }  
	           //     		    << '\t' << itr->second << '\n'; 
	    }

#endif

typedef std::vector<float> Vectors1d;
typedef std::vector<Vectors1d> Vectors2d;
typedef std::map<int, Vectors2d> MapOf2dVectors;
//std::map<std::string, int>::iterator it = mapOfWordCount.begin();

#if 1
namespace std {
	istream& operator >> (istream& is, pair<int, Vectors2d >& ps)
	{
		return is >> ps.first;// >> ps.second;
	}
	ostream& operator << (ostream& os,  pair<int, Vectors2d>& ps)
	{
		return os << ps.first;// << "==>>" << ps.second;
	}
}
#endif

#include <bits/stdc++.h> 

#if 0

#if 1

int main() {
//	std::string file = "one two three four five six seven eight"; 
//	std::istringstream is(file);
  
        std::string path("numbersfile");
        std::istringstream is(path, std::ios_base::binary);
	std::map<std::string, std::string> mps;
	std::insert_iterator< std::map<std::string, std::string> > mpsi(mps, mps.begin());
	const std::istream_iterator<std::pair<std::string,std::string> > eos; 
	std::istream_iterator<std::pair<std::string,std::string> > its (is);
	std::copy(its, eos, mpsi);
	std::copy(mps.begin(), mps.end(), std::ostream_iterator<std::pair<std::string,std::string> >(std::cout, "\n"));
}



#endif


#if 1
namespace std {
	istream& operator >> (istream& is, pair<string, string>& ps)
	{
		return is >> ps.first >> ps.second;
	}
	ostream& operator << (ostream& os, const pair<const string, string>& ps)
	{
		return os << ps.first << "==>>" << ps.second;
	}
}
#endif
#endif
#include <bits/stdc++.h> 


#if 0

void Map::SetMapSize(int sizeX, int sizeY, const char *filename)
{
    std::ofstream out(filename);
    out << "[Map]" << std::endl;
    MapSizeVector[sizeX][sizeY];

    for(int i = 0; i <= sizeX; i++)
    {
        for(int j = 0; j <= sizeY; j++)
        {
            std::ostream_iterator<std::string> output_iterator(out, " ");
        }
    }
}

#endif

#if 0

int main() {
//	std::string file = ""; 
        std::string path("numbersfile");
//	std::istringstream is(file);
        std::istringstream outfile(path, std::ios_base::binary);
	std::map<int, Vectors2d> mps;

	std::insert_iterator< std::map<int, Vectors2d> > mpsi(mps, mps.begin());

	const std::istream_iterator<std::pair<int,Vectors2d> > eos; 

	std::istream_iterator<std::pair<int,Vectors2d> > its (outfile);

	std::copy(its, eos, mpsi);

	std::copy(mps.begin(), mps.end(), std::ostream_iterator<std::pair<int,Vectors2d> >(std::cout, "\n"));

#if 0
	std::ofstream outfile(path, std::ios_base::binary);
	//std::copy(mps.begin(), mps.end(), std::ostreambuf_iterator<char>(outfile));
	std::insert_iterator< std::map<int, Vectors2d> > mpsi(mps, mps.begin());
	const std::istream_iterator<std::pair<int,Vectors2d> > eos; 
	std::istream_iterator<std::pair<int,Vectors2d> > its (outfile);
	std::copy(its, eos, mpsi);

	outfile.close(); 

	std::ifstream infile(path,std::ios_base::binary);
	std::istreambuf_iterator<char> iter(infile);
	//std::copy(iter, std::istreambuf_iterator<char>(),    std::back_inserter(mp1)); // this leaves newVector empty

#endif




}



#endif
//for (auto itr = mps.begin(); itr != mps.end(); ++itr) {
//                   cout << itr->first;

void readfromfile(std::ifstream& infile, MapOf2dVectors& mapof2dvector) {

        int key;
        float value;
        cout <<"reading from file \n" << endl;

#if 0
      // cout << "sizeof mapsof vector " << mapof2dvector.

       MapOf2dVectors::iterator  it;
       infile >> value;

       cout <<"first value" << value << endl;
       while (!infile.eof()) {
             infile>>value;
             cout << "value" << value <<endl;

       }
     
#endif
  
#if 0 
	for (auto iter = mapof2dvector.begin(); iter != mapof2dvector.end(); ++iter) {

                infile>>key;
		//infile>> key;
                //iter->first = key;
                // iter->first;
                cout << "key is " <<key << endl;

		for (auto j = iter->second.begin(); j != iter->second.end(); ++j) {

                        cout <<endl;
			for (auto k = j->begin(); k != j->end(); ++k) {

				infile>> value;

                                cout << "*k    " << value ;

			}

		}

	}

   mps.insert({102,feature});
        


#endif
       

#if 1
	// Open the File
	//std::ifstream in(fileName.c_str());

	std::vector<std::map<int, int>>adjacencies;
	//std::string line;

 
	// Check if object is valid
	if(!infile)
	{
		std::cerr << "Cannot open the File : "<<infile<<std::endl;
		//return false;
	}

 
	std::string str;
        unsigned data[4*11];
        unsigned char *ptr = NULL;
        int *ptr1 = NULL;
        int index = 0;
        int size = 0;
	// Read the next line from File untill it reaches the end.
	while (std::getline(infile, str))
	{



#if 0
                 size = str.length();
                 index = 0;
                 //ptr1 = (int *)str.data();
                 memcpy(&data[0], str.data(), 44);
                 ptr1 = (int *)&data[0];

                
                 while ( index < 4) {
                   cout << "contet " << *ptr1 << endl;
                    index += 4;
                    ++ptr1;
                  }
           
#endif

#if 0
                //std::string str1 = "one two three four five six seven eight";
		std::istringstream is(str);
		std::map<int, Vectors2d> mps;

		std::insert_iterator< std::map<int, Vectors2d> > mpsi(mps, mps.begin());

		const std::istream_iterator<std::pair<int,Vectors2d> > eos; 
		std::istream_iterator<std::pair<int,Vectors2d> > its (is);

		std::copy(its, eos, mpsi);

		std::copy(mps.begin(), mps.end(), std::ostream_iterator<std::pair<int,Vectors2d> >(std::cout, "\n"));



#endif
                //key = atoi(str);
                //cout <<"key is" << key <<endl;

#if 1
		std::map<int,int> temp; // holder for adjacent nodes as we find them
                
		std::stringstream ss(str); // stream to ease parsing of nodes from line
		std::string node;
                int i = 0;
                ss>> node;
                std::stringstream ss2(node);
                //int key;
                ss2>>key;
                std::cout << "key is " << key <<std::endl;

		while (ss >> node) // get adjacent node on this line until end of line
		{
			 std::stringstream ss2(node);//ss2(node); //stream to ease taking nodes apart
			//int key;
			char comma;
			float weight;
                        ss2>>weight;
                        //std::cout << "key is " << key <<std::endl;
                        ++i;
#if 0 
			if (ss2 >> key >> comma >> weight) // take apart node
			{
				temp[key] = weight; // put adjacent node in list
			}
			else
			{
				std::cerr << "File is bogus. Bailing\n";
				//return -1;
			}
#endif

#if 1

			Vectors1d myVector;
			Vectors2d feature;

			myVector.resize(FEATURE_DIM); 
			feature.resize(FRAME_COUNT);

			int p1 = 0;
			int p2 = 0;

			//cout << "size of feature    " << feature.size() <<endl;

#if 1
			int size = feature.size();
			int size2 = myVector.size();
			while ( p1 < size) {

				while ( p2 < size2) {
					ss2>>weight;
                                        myVector.at(p2) = weight;
                                        cout <<"weight is " <<weight <<endl;
					++p2;

				}
				feature.push_back(myVector);
				++p1;
			}  


                          mapof2dvector[key] = feature;
#endif


#endif                        

#if 0
                       mapof2d::iteartor it = map.begin();
                       auto it = map.begin();

                        map.insert
                        it->firat = 
                        j = it->second.begin();
                        k = 
			for (auto iter = mapof2dvector.begin(); iter != mapof2dvector.end(); ++iter) {

                                                                  
 				//iter->first = key;
				cout << "key is " <<key << endl;

				for (auto j = iter->second.begin(); j != iter->second.end(); ++j) {


					for (auto k = j->begin(); k != j->end(); ++k) {

						ss2>>weight;
						*k = weight;
                                       
						cout << "*k    " << weight ;

					}

                                   

				}

			}





#endif



		}


                cout <<"---------now new node-------------" << i <<endl; 
	#if 0	
                adjacencies.push_back(temp); // put node and all adjacencies in list

		try
		{
			auto weight_of_15_8 = adjacencies[15-1].at(8);
			//-1 because origin 0 indexing
		}
		catch(std::out_of_range &)
		{
			std::cerr << "node 15 is not adjacent to 8\n";
		}

        #endif


       #endif
                std::cout << "size of string" << str.size() << std::endl;
		// Line contains string of length > 0 then save it in vector
		if(str.size() > 0) {
			//vecOfStrs.push_back(str);
                  }
	}
	//Close The File
	//in.close();
	//return true;



#endif

 
}



void writetofile(std::ofstream &outfile, MapOf2dVectors & mapof2dvector) {


	for (auto iter = mapof2dvector.begin(); iter != mapof2dvector.end(); ++iter) {

		outfile<< iter->first;
		//cout << "key in file is " << iter->first;
		outfile<<" ";
		auto j = iter->second.begin(); 
                //++j;
		while ( j != iter->second.end()) {
			for ( auto k = j->begin(); k != j->end(); ++k) {
				outfile<< *k;
				outfile<<" ";
				//cout << "value to file" << *k;
			}
			//outfile <<",";
			++j;
		}


	}



}



#if 1

//#define WRITE_FILE 1000

#define READ_FILE 1001
//void display(auto& v);
int main(int argc, char *argv[])
{

#if 0
    std::string path("numbersfile");

    std::vector<int> myVector{1,16,32,64};
    std::vector<int> newVector{};

    std::ofstream FILE(path,std::ios::out | std::ofstream::binary);
    std::copy(myVector.begin(),myVector.end(),std::ostreambuf_iterator<char>(FILE));
    FILE.flush(); // required here

    std::ifstream INFILE(path,std::ios::in | std::ifstream::binary);
    std::istreambuf_iterator<char> iter(INFILE);
    //std::copy(iter.begin(),iter.end(),std::back_inserter(newVector)); //this doesn't compile
    std::copy(iter,std::istreambuf_iterator<char>{},std::back_inserter(newVector)); // this leaves newVector empty

#endif

      if (argc != 3) {
         cout <<"invalle args" <<endl;
      } 

      int key = atoi(argv[1]);

      cout <<" key is" << key;

      string filename = argv[2];

#ifdef WRITE_FILE
     std::ofstream ofile(filename, std::ios::out | std::ofstream::binary | std::ofstream::app);
     assert (!ofile.fail( )); 

#endif

#ifdef READ_FILE
     int vlaue = 0;
    int begin;
    int end;
    std::ifstream infile;
     infile.open(filename, std::ios::in | std::ifstream::binary);


      if (!infile.is_open()) {
           cout <<" failed to open" <<endl;
           return -1; 
       } 


    assert (!infile.fail( )); 

    infile.seekg ( 0, ios::beg);
    //begin = infile.tellg();
   // infile.seekg (0, ios::end);
   // end = infile.tellg();

    //infile >> vlaue;

    //if (!infile.fail()) {
      // cout <<"\nFailed to get number of grid points" <<endl;
       //return -1; 
    // }
     //cout << "value------" << vlaue << "begin" << begin << "end" << end <<endl;

#endif
 
    {

            std::cout << "this is test vesrion" <<endl;
	    std::string path("numbersfile");
            //std::map<int,std::vector<std::vector<int> >>  mps, mp1;
            std::map<int,Vectors2d >  mps, mp1;
            Vectors1d myVector{ 1.0,16.0,32.0,64.0 };
            Vectors2d feature;

            
            myVector.resize(FEATURE_DIM); 
            feature.resize(FRAME_COUNT);

            int p1 = 0;
            int p2 = 0;

            cout << "size of feature    " << feature.size() <<endl;

#if 1
            int size = feature.size();
            int size2 = myVector.size();
            while ( p1 < size) {
                while ( p2 < size2) {
                    myVector.at(p2) = 3.2929;
                    ++p2;
                }
                feature.push_back(myVector);
                ++p1;
             }  


     #endif        
            // vector< vector<int> > vvi;

	    //assuming you have a "2D" vector vvi (vector of vector of int's)
	    Vectors2d::iterator row;
	    Vectors1d::iterator col;
	    for (row = feature.begin(); row != feature.end(); row++) {
		    for (col = row->begin(); col != row->end(); col++) {
			    // do stuff ...
                        
                      // cout << "value of" << *col << endl;
		    }
	    }


             //auto &m = feature;

       
             cout <<"size of efature" << feature.size(); 

#if 0
	     for(auto i = feature.begin() ; i<feature.end() ; i++)
	     {
		     for(auto j = i->begin() ; j<i->end() ; j++)
			     cout << *j <<" ";
		     cout <<"\n";  
		     //similarly you can do other things
	     }

#endif

           
	    MapOf2dVectors mapof2Dvectors;
	    Vectors2d temp;
	   // mapof2Dvectors[0].push_back(temp);

            mapof2Dvectors[0] = feature;



	    // Displaying the 2D vector 

	    // initialize container 
	    //map<int, int> mp, mp1; 

	    // insert elements in random order 
	    //  mps.insert({ 2, feature }); 
	    //mp.insert({ 1, 40 }); 

            p2 = 0;
           // while (p2 < 10) {
                  mps.insert({key,feature});
                 ++p2;

             // }

             //

	    // inserts all elements in range 
	    // [begin, end) in mp1 
	    //  mp1.insert(mps.begin(), mps.end()); 

#if 0
	    // prints the elements 
	    cout << "Elements in mp1 are\n"; 
	    cout << "KEY\tELEMENT\n"; 
	    for (auto itr = mps.begin(); itr != mps.end(); ++itr) { 
		   cout << itr->first;

		   // Displaying the 2D vector 
		   for (int i = 0; i < itr->second.size(); i++) { 
			   for (int j = 0; j < itr->second[i].size(); j++) 
				   cout << itr->second[i][j] << " "; 
				   cout << endl; 
                    }  
	           //     		    << '\t' << itr->second << '\n'; 
	    } 
#endif

	   // std::vector<int> myVector{ 1,16,32,64 };

          


          //readfromfile(auto &infile, auto &mapof2dvector) 
            //ofile.flush();

#ifdef  WRITE_FILE
          writetofile(ofile, mps);
#endif

#ifdef READ_FILE
          readfromfile(infile, mp1) ;
#endif
           //ofile.flush(); 



#if 0

//	std::map<int, feature> mps;

	std::insert_iterator< std::map<int, Vectors2d> > mpsi(mps, mps.begin());

	const std::istream_iterator<std::pair<int,Vectors2d> > eos; 

	std::istream_iterator<std::pair<int,Vectors2d> > its (is);

	std::copy(its, eos, mpsi);

	std::copy(mps.begin(), mps.end(), std::ostream_iterator<std::pair<int,Vectors2d> >(std::cout, "\n"));


#endif

#if 0
	    std::istringstream outfile(path, std::ios_base::binary);
	    //std::copy(mps.begin(), mps.end(), std::ostreambuf_iterator<char>(outfile));
	    std::insert_iterator< std::map<int, Vectors2d> > mpsi(mps, mps.begin());
	    const std::istream_iterator<std::pair<int,Vectors2d> > eos; 
	    std::istream_iterator<std::pair<int,Vectors2d> > its (outfile);
            std::copy(its, eos, mpsi);

	    //outfile.close(); 

	    std::ifstream infile(path,std::ios_base::binary);
	    std::istream_iterator<std::pair<int, Vectors2d>> iter(infile);
	    //std::copy(iter, std::istream_iterator<std::pair<int,Vectors2d>>(), std::back_inserter(mp1)); // this leaves newVector empty
            std::copy(mps.begin(), mps.end(), std::ostream_iterator<std::pair<int,Vectors2d> >(std::cout, "\n"));
#endif


            MapOf2dVectors::iterator itr;


           
            cout <<"readback from file " <<endl;
             int key = 0;
            for (auto itr = mp1.begin(); itr !=mp1.end(); ++itr) {

                key = itr->first;
                cout << "key from new file " << key;

                for ( auto j = itr->second.begin(); j != itr->second.end(); ++j) {

                    for (auto k = j->begin(); k != j->end(); ++k) {

                           cout << "value" << *k << endl;   

                    }

                }

              }


            //display(newVector);          
	   // infile.close(); // close explicilty for consistency 
            //ofile.close();
    }

#ifdef WRITE_FILE

    ofile.close();

#endif

#ifdef READ_FILE
    infile.close();

#endif

    return 0;
}

#endif

//void display(auto& v) {

 // for (auto & i = v.begin(); i != v.end(); ++i)
  //     std::cout << *i << ' ';

#if 0
  for ( int i = 0; i < v.size(); ++i) {

    cout << v[i] << "endl";
  }
#endif


//}


