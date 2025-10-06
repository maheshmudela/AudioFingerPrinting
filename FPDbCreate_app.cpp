/*
 * Copyright (C) 2006-2016  Music Technology Group - Universitat Pompeu Fabra
 *
 * This file is part of Essentia
 *
 * Essentia is free software: you can redistribute it and/or modify it under
 * the terms of the GNU Affero General Public License as published by the Free
 * Software Foundation (FSF), either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE.  See the GNU General Public License for more
 * details.
 *
 * You should have received a copy of the Affero GNU General Public License
 * version 3 along with this program.  If not, see http://www.gnu.org/licenses/

   Edited and writen by mahesh.singh@multitvsolution.com

*/

#include <iostream>
#include <fstream>
#include <iterator>
#include <essentia/algorithmfactory.h>
#include <essentia/essentiamath.h>
#include <essentia/pool.h>
#include "credit_libav.h"
#include <bits/stdc++.h> 
#include <limits>

using namespace std;
using namespace essentia;
using namespace essentia::standard;
#define FEATURE_DIM  13
#define FRAME_COUNT  50
#define WRITE_FILE 1000
#define LPC_ENABLE 1002 

#define BPFILTER    1003

#define AUDIO_WR    1004

#define MELBANDS    1005
//#define READ_FILE 1001

typedef std::vector<Real> Vectors1d;
typedef std::vector<Vectors1d> Vectors2d;
typedef std::map<int, Vectors2d> MapOf2dVectors;

typedef vector<Real> FeatureV;
typedef vector<FeatureV> Feature2D;
typedef vector<int,Feature2D> Feature3D;
typedef map<int, Feature2D > MapFeatureT;



void readfromfile(std::ifstream& infile, MapOf2dVectors& mapof2dvector) {

        int key;
        Real value;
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
		cout<<"Cannot open the File:" <<endl;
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
			Real weight;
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



void writetofile(std::ofstream &outfile, MapOf2dVectors & mapof2dvector, int frameCount) {


	float  marker = FLT_MAX;
	for (auto iter = mapof2dvector.begin(); iter != mapof2dvector.end(); ++iter) {

		outfile<<frameCount;
		outfile<<" ";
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
			//outfile <<marker;
			++j;
		}


	}

	outfile<<"\n";


}



//using featureV = std::vector<float>;
//using MyMap = std::map<unsigned int, MyVec>;

//vector<float>feature;

//void writefeatureMap(int fileindex,  

#if 0
typedef struct feature {

          float feature[10];

}Feature_t;


typedef struct frameFeature {

                  int file_index;
		  int frame_count;
		  Feature_t featureVector[200]; // hold fetaure of 200 frame at max. 

} FrameFeature_t;

#endif


#if 1
void display(Vectors1d &v) {
   
   cout <<endl<<endl;
   for (auto i = v.begin(); i != v.end(); ++i)
         std::cout << *i << ' ';
                
} 



#if 0
void SaveinFileStruct( auto &file, FrameFeature_t *data) {

      file<<data;



}	
#endif

void displayMap(MapFeatureT &mapFeature) {

  unsigned j= 0;
  unsigned k = 0;
  cout << "displaying feature vector \n" <<endl;
  for(auto ii=mapFeature.begin(); ii!=mapFeature.end(); ++ii){
	  cout << (*ii).first << "-------------------------: ";
	  Feature2D  feature2DVec = (*ii).second;

#if 1
	  for ( std::vector<std::vector<int>>::size_type i = 0; i < feature2DVec.size(); i++ )
	  {
		  for ( std::vector<int>::size_type j = 0; j < feature2DVec[i].size(); j++ )
		  {
			  std::cout << feature2DVec[i][j] << ' ';
		  }
		  std::cout << std::endl;
	  }

	  getchar();

#endif

   }
}

#if 0
void saveinfile(auto &v, auto &filedata) {

    std::ostream_iterator<float> output_iterator(filedata);
    std::copy(v.begin(), v.end(), output_iterator); 	

#if 0  
   for (auto i = v.begin(); i != v.end(); ++i) {
    
           filedata << *i << ' ';      
	   //filedata << "Again hello, world!" << endl;

   }

#endif

 //  filedata.close();
}

#endif

#if 0
void  saveMapfile( auto &fileStream, auto &mapFeature) {

	int size = 0; 

        //fileStream << mapFeature;

#if 1
       	for(auto ii=mapFeature.begin(); ii!=mapFeature.end(); ++ii){
	  fileStream << (*ii).first;
	  Feature2D  feature2DVec = (*ii).second;
         
	  cout <<"feature vector size " << feature2DVec.size() << endl; 
	  std::ostream_iterator<float> output_iterator(fileStream);
          //std::copy(v.begin(), v.end(), output_iterator); 	
	  //
	  //
	  // ofstream output_file("example.txt");
	  //ostream_iterator<int> output_iterator(fileStream);

	  size = feature2DVec.size();
	  for ( int i = 0 ; i < size ; i++ ) 
		  copy(feature2DVec.at(i).begin(), feature2DVec.at(i).end(), output_iterator);

#if 0
		  for ( std::vector<std::vector<int>>::size_type i = 0; i < feature2DVec.size(); i++ )
		  {

			  for ( std::vector<int>::size_type j = 0; j < feature2DVec[i].size(); j++ )
			  {
				  fileStream << feature2DVec[i][j] << ' ';
			  }
			  //std::cout << std::endl;
		  }

	  //getchar();

#endif

	}
	

#endif	
#if 0
	template<class A, class B>
		void fn SaveMap(std::map<A, B>& savethismap)
		{
			ofstream tfStream("filename");
			tfStream << savethismap.size() << std::endl;
			typedef std::pair<const A, B>& pr;
			BOOST_FOREACH(pr p, savethismap)
			{
				tfStream >> p.first << std::endl << p.second << std::endl;
			}
			tfStream.close();
		}


        for(std::map<std::string, std::string>::iterator it = m->begin(); it != m->end(); it++) {
                fprintf(fp, "%s=%s\n", it->first.c_str(), it->second.c_str());
                count++;
        }

	
#endif
        
	
}


#endif
#if 0
void readVector(Vectors1d &v, Vectors1d &featureV) {


	std::istream_iterator<float> input(v);
	std::copy(input, std::istream_iterator<float>(),    
			std::back_inserter(featureV));

}


#endif
#endif


FILE *featureFile = NULL;


int main(int argc, char* argv[]) {

  if (argc != 6) {
    cout << "Error: incorrect number of arguments." << endl;
    cout << "Usage: " << argv[0] << " audio_input yaml_output" << endl;
    //creditLibAV();
    exit(1);
  }


  string audioFilename = argv[1];
  string outputFilename1 = argv[2];
  string outputFilename = "y.yml";
  string datafilename = argv[3];
  int fileIndex = atoi(argv[4]);
  int FrameCount = atoi(argv[5]);
  string datafilename1 = "lpcCoeffDb";
  string datafilename2 = "melbandDb";

  //FrameFeature_t 

  // register the algorithms in the factory(ies)
  essentia::init();
  Pool pool;

  /////// PARAMS //////////////
  //int sampleRate = 44100;
  //int frameSize = 2048;
  //int hopSize = 1024;
  int sampleRate = 8000;
  int frameSize = 2048;
  int hopSize = 1024;
  int CutOffFreq = 200;//20;// 800;  //hz
  int bw         = 2000;//3000;//1500;  //hz

  float ms1 = sampleRate/1000;
  float frame_ms = frameSize/ms1;

  cout << "frame size in ms  " << frame_ms <<"frameszie   " <<frameSize<<" smaple rate   " <<sampleRate<< endl;

#if 0
  ofstream filedata;
  filedata.open("data5.txt", ios_base::app);

  ofstream filedata2;
  filedata2.open("indexAndSize.txt", ios_base::app);

  ifstream fileIn;
  fileIn.open("data4.txt");

   featureFile = fopen("data10.txt", w);

   if (featureFile == NULL) {

       cout <<"unable to open file" <<endl;

   }


#endif

#if 0

      int key = atoi(argv[1]);

      cout <<" key is" << key;

      string filename = argv[2];

#endif

#ifdef WRITE_FILE
     std::ofstream ofile(datafilename, std::ios::out | std::ofstream::binary | std::ofstream::app);
     assert (!ofile.fail( )); 

#ifdef LPC_ENABLE
     std::ofstream ofile1(datafilename1, std::ios::out | std::ofstream::binary | std::ofstream::app);
     assert (!ofile1.fail( ));
#endif


#ifdef MELBANDS
  std::ofstream ofile2(datafilename2, std::ios::out | std::ofstream::binary | std::ofstream::app);
     assert (!ofile2.fail( ));

#endif
#endif

#ifdef READ_FILE
     int vlaue = 0;
    int begin;
    int end;
    std::ifstream infile;
     infile.open(datafilename, std::ios::in | std::ifstream::binary);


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
 


  FeatureV spectrumVec;
  Feature2D  spectrum2DVec; 
   Feature2D melband2Dvec;
  FeatureV featureVec;
  Feature2D  feature2DVec; 
   Feature2D  lpc2DVec;
  //Feature3D   feature3DVec;
  featureVec.resize(FEATURE_DIM); 
  feature2DVec.resize(FRAME_COUNT);


  MapFeatureT  mapFeature, UpmapFeature;
  MapFeatureT  mapSpectrum, UpmapSpectrum;
  MapFeatureT LpcMap, UpmapLpc ;

  MapFeatureT  melbMap,  UpmelbMap;

#ifdef LPC_ENABLE

#endif
  //FrameFeature_t fileFeatureMap;

//    map.insert( std::make_pair( 10, vector<MyClass>() ) );

//    map.insert( std::make_pair( 10, vector<MyClass>() ) );

//    map.insert( std::make_pair( 10, vector<MyClass>() ) );
  // we want to compute the MFCC of a file: we need the create the following:
  // audioloader -> framecutter -> windowing -> FFT -> MFCC

  AlgorithmFactory& factory = standard::AlgorithmFactory::instance();

  Algorithm* audio = factory.create("MonoLoader",
                                    "filename", audioFilename,
                                    "sampleRate", sampleRate);



  Algorithm* fc    = factory.create("FrameCutter",
                                    "frameSize", frameSize,
                                    "hopSize", hopSize);

#ifdef BPFILTER
  Algorithm* bpf   = factory.create("BandPass",
		                   "sampleRate",sampleRate,
				   "cutoffFrequency", CutOffFreq,
				   "bandwidth", bw);
#endif

  Algorithm* w     = factory.create("Windowing",
                                    "type", "blackmanharris62");

  Algorithm* spec  = factory.create("Spectrum");
  Algorithm* mfcc  = factory.create("MFCC");

#ifdef LPC_ENABLE	
 Algorithm	*lp = AlgorithmFactory::create("LPC");
#endif

#ifdef MELBANDS

  Algorithm* melBands = factory.create("MelBands",
                                       "sampleRate", sampleRate,
		                               "numberBands", 40,
		                               "lowFrequencyBound", 0,
		                               "highFrequencyBound", sampleRate/2);

//  Algorithm* rd       = factory.create("RhythmTransform",
//				                       "frameSize", rmsFrameSize,
//				                       "hopSize", rmsHopSize);


#endif

#ifdef AUDIO_WR

  Algorithm* audioWriter = factory.create("MonoWriter",
                                     "filename", outputFilename1,
				     "format", "wav",
				     "sampleRate", sampleRate
				     );

  vector<Real> alladuio; // concatenated audio file output
 
#endif

  // aggregate the results
  Pool aggrPool; // the pool with the aggregated MFCC values, 

  // mean of all  MFCC, Varinace, and min and MAX.
  //
  const char* stats[] = { "mean", "var", "min", "max" };

  Algorithm* aggr = AlgorithmFactory::create("PoolAggregator",
                                             "defaultStats", arrayToVector<string>(stats));
 


  Algorithm* Ymloutput = AlgorithmFactory::create("YamlOutput",
                                               "filename", outputFilename);


  /////////// CONNECTING THE ALGORITHMS ////////////////
  cout << "-------- connecting algos ---------" << endl;

  //MapFeatureT featureMap;
 // FrameCutter -> Windowing -> Spectrum
  vector<Real> frame, windowedFrame;

 
  // Audio -> FrameCutter
  vector<Real> audioBuffer, audioBuffer2;

  // setting the audio buffers.
  audio->output("audio").set(audioBuffer);
#ifdef BPFILTER
  bpf->input("signal").set(audioBuffer);
  bpf->output("signal").set(audioBuffer2);
  fc->input("signal").set(audioBuffer2);
#endif
#ifndef BPFILTER
 fc->input("signal").set(audioBuffer);

#endif

  fc->output("frame").set(frame);


  w->input("frame").set(frame);

  w->output("frame").set(windowedFrame);
  spec->input("frame").set(windowedFrame);

#ifdef LPC_ENABLE 
  lp->input("frame").set(windowedFrame);
#endif

  // Spectrum -> MFCC
  vector<Real> spectrum, lpc, reflection, mfccCoeffs, mfccBands;

  //vector <float> featureValue;

  spec->output("spectrum").set(spectrum);
#ifdef MELBANDS

  // set melbands:
  FeatureV melbands;
  melBands->input("spectrum").set(spectrum);
  melBands->output("bands").set(melbands);
#endif 
  mfcc->input("spectrum").set(spectrum);
  mfcc->output("bands").set(mfccBands);
  mfcc->output("mfcc").set(mfccCoeffs);
#ifdef LPC_ENABLE
  lp->output("lpc").set(lpc);
  lp->output("reflection").set(reflection);
#endif

#ifdef AUDIO_WR

  // write results to file
  //cout << "-------- writing results to file " << outputFilename1 << "totla file size in ms " << (frame_ms*index) << "total farme " << index <<" ---------" << endl;

    // write to output file
    //audioWriter->input("audio").set(alladuio);

#endif


   cout <<"size of lpc " << lpc.size() <<" reflection size "<< reflection.size() <<endl;

   //getchar();
  /////////// STARTING THE ALGORITHMS //////////////////
  cout << "-------- start processing " << audioFilename << " --------" << endl;

  audio->compute();

  cout << "audio buffer size " << audioBuffer.size() <<endl;

  cout << "frame szie " << frame.size() <<endl;

  //fileFeatureMap.file_index = 0;

  int index = 0;
  while (true) {
   
#ifdef BPFILTER	  
    bpf->compute();

#endif
    // compute a frame
    fc->compute();
     //cout << "index" << index <<endl;
     cout << "frame szie " << frame.size() << "audio buffer size" << audioBuffer.size() << endl;
     //display(mfccCoeffs);
     //display(mfccBands);

    // if it was the last one (ie: it was empty), then we're done.
    if (!frame.size()) {
      break;
    }

    // if the frame is silent, just drop it and go on processing
    if (isSilent(frame)) continue;

    w->compute();
    spec->compute();
    
#ifdef MELBANDS
     melBands->compute(); 
#endif
    mfcc->compute();

#ifdef LPC_ENABLE	
    lp->compute();
#endif

    // this pool, and how to append data in pool. 
    pool.add("lowlevel.mfcc", mfccCoeffs);

#ifdef MELBANDS
     melband2Dvec.push_back(melbands);
#endif
    //vectorTemp.push_back(vector<float>(index2));
   // featureVec.push_back(mfccCoeffs);
     feature2DVec.push_back(mfccCoeffs);
     spectrum2DVec.push_back(spectrum);
#ifdef LPC_ENABLE
     lpc2DVec.push_back(reflection);
     cout <<"size of lpc filter " << lpc.size() <<endl;
     

     //display(lpc);

     cout <<"size of lpc " << lpc.size() <<" reflection size "<< reflection.size() <<"  sizeof malband  " <<melbands.size() <<endl;

     
     //display(reflection);

      cout << "size of mfccBands " << mfccBands.size() << " spectrum " << spectrum.size() <<endl;

     //display(mfccBands);


     cout <<"spcetrum  " <<endl;

     //display(spectrum);

    // getchar();
#endif

     // Feature_t featureVector[200];
 
    //display(mfccCoeffs) ; 

    //display(mfccBands) ;
    vector<float>::iterator it = mfccCoeffs.begin(); 
    //memcpy(&fileFeatureMap.featureVector[index].feature[0], (float*)&*it, mfccCoeffs.size());
    //localCopy(mfccCoeffs, &fileFeatureMap.featureVector[index].feature[0]);

#if 0
    int m = 0;
   while ( m < 10) {

      cout <<"value" << fileFeatureMap.featureVector[index].feature[m] <<endl;
      ++m;
   }

#endif

    //feature3DVec.push_back(vector<float>());
//    map.insert( std::make_pair( 10, vector<MyClass>() ) );
    //saveinfile(mfccCoeffs, filedata); 
    ++index;
 #ifdef AUDIO_WR
     //alladuio.insert(alladuio.end(), frame.begin() , frame.end());
    // alladuio.insert(alladuio.end(), (audioBuffer2.begin()), audioBuffer2.end());
    // audioBuffer2.clear();
#endif

   
   //  ++index;
  }

#ifdef AUDIO_WR
     //alladuio.insert(alladuio.end(), frame.begin() , frame.end());
     alladuio.insert(alladuio.end(), (audioBuffer2.begin()), audioBuffer2.end());
     //audioBuffer.clear();
#endif


  //fileFeatureMap.frame_count = index;
  mapFeature.insert(std::make_pair( fileIndex, feature2DVec ) );
  mapSpectrum.insert(std::make_pair( fileIndex, spectrum2DVec ) );

#ifdef LPC_ENABLE
  LpcMap.insert(std::make_pair(fileIndex, lpc2DVec));

#endif

#ifdef MELBANDS

    melbMap.insert(std::make_pair(fileIndex,melband2Dvec)); 
#endif

#ifdef AUDIO_WR

  // write results to file
    cout << "-------- writing results to file " << outputFilename1 << "totla file size in ms " << (frame_ms*index) << "total farme " << index <<" ---------" << endl;

    // write to output file
    audioWriter->input("audio").set(alladuio);
    audioWriter->compute();

#endif

#ifdef  WRITE_FILE
          writetofile(ofile, mapFeature, index);
#ifdef LPC_ENABLE
	  writetofile(ofile1, LpcMap, index);
          //writetofile(ofile, mapSpectrum, index);
#endif
#endif

#ifdef MELBANDS

       writetofile(ofile2, melbMap, index);
#endif

#ifdef READ_FILE
          readfromfile(infile, UpmapFeature) ;
#endif
 
#if 0
   
   filedata2<<fileIndex;
   filedata2<<index;
   filedata<<feature2DVec;
#endif
  
   // feature3DVec.push_back(Feature2D());

   //feature3DVec[0].push_back(feature2DVec);

    //sollist[0][0].push_back(value);
    //feature3DVec.push_back(feature2DVec);

   //filedata2 <<feature3DVec; 
/*
 

     FeatureV featureVec;
     Feature2D  feature2DVec;
     MapFeatureT  mapFeature;

 
 */
#if 0

  fileFeatureMap.frame_count = index;
  mapFeature.insert(std::make_pair( fileIndex, feature2DVec ) );

  FeatureV feature_vector;

  saveMapfile(filedata,mapFeature);
#endif

  //displayMap(mapFeature);

#if 0
  unsigned j= 0;
  unsigned k = 0;
  cout << "displaying feature vector \n" <<endl;
  for(auto ii=mapFeature.begin(); ii!=mapFeature.end(); ++ii){
	  cout << (*ii).first << "-------------------------: ";
	  Feature2D  feature2DVec = (*ii).second;

#if 1
	  for ( std::vector<std::vector<int>>::size_type i = 0; i < feature2DVec.size(); i++ )
	  {
		  for ( std::vector<int>::size_type j = 0; j < feature2DVec[i].size(); j++ )
		  {
			  std::cout << feature2DVec[i][j] << ' ';
		  }
		  std::cout << std::endl;
	  }

	  getchar();

#endif

#if 0
	  auto ii = 
	  for (j=0; j<feature2DVec.size(); j++){

		   auto ii = feature2DVec[ 
                   //feature_vector.push_back(feature2DVec[j]);
		  for (k = 0; feature_vector.size(); k++) { 
		      cout << feature_vector[k] << " ";
		  }
	  }


#endif
	  cout << endl;
  }

#endif

#if 1
            cout <<"readback from file " <<endl;
             int key = 0;
            for (auto itr = UpmapFeature.begin(); itr !=UpmapFeature.end(); ++itr) {

                key = itr->first;
                cout << "key from new file " << key;

                for ( auto j = itr->second.begin(); j != itr->second.end(); ++j) {

                    for (auto k = j->begin(); k != j->end(); ++k) {

                           cout << "value" << *k << endl;   

                    }

                }

              }


#endif

  //map<int,vector<vector(float)>>
  //
  //
  //saveinfile(mfccCoeffs); 

  // agg is aggregrator, that aggregates the pool of all MFCC, frames, vectors
  // aggregrator find mean, max and mini and vrainace of all the MFCC pattaren.
  // 
  // input to agg from pool., this agg input is pool, that is set of all values 
  aggr->input("input").set(pool);
 
  // the agregated module , which aggregate pool data is  out is on poool named aggrPool.
  aggr->output("output").set(aggrPool);
 
  aggr->compute();

  // write results to file
  cout << "-------- writing results to file " << outputFilename << " ---------" << endl;

  // input to YamlOUtput .
  Ymloutput->input("pool").set(aggrPool);

  // output to file.
  Ymloutput->compute();

  vector <double> featureV;


#if 0
  while (!fileIn.eof()) {

      cout <<"erading from file" <<endl;	  
      readVector(fileIn, featureV);
      //display(featureV);

   }

#endif

  // here again i want to read the data from the yml file and compare
  // read data from yml and put in pool and pass to the comparion
  //comparefeature(pool);
  //
#if 0
  ofstream filedata;
   filedata.open("data2.txt", ios::app);

  filedata << "hello this test" <<endl;

  filedata.close();
#endif
#ifdef WRITE_FILE

    ofile.close();

#endif

#ifdef READ_FILE
    infile.close();

#endif

#ifdef AUDIO_WR
  delete audioWriter;
#endif

  delete audio;
  delete fc;
  delete w;
  delete spec;
  delete mfcc;
  delete aggr;
  delete Ymloutput;

  essentia::shutdown();

  return 0;
}



#if 0

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main()
{
    ofstream file("sample.txt");
    file << "Hello, world!" << endl;
    file.close();

    file.open("sample.txt", ios_base::ate);
    file << "Again hello, world!" << endl;
    file.close();

    file.open("sample.txt", ios_base::ate);
    file << "And once again - hello, world!" << endl;
    file.close();

    string str;
    ifstream ifile("sample.txt");
    while (getline(ifile, str))
        cout << str;
}

#endif




#if 0


int compareFeature(pool, filename) {


    // this will read data from yml file  one by one

   while ( there is data in file) {

       find equlidian distnace of currnet pool vector and vector from file.
        if (distance < threshold) {

           // print there is match.

	}


   }	   



}




int findduration() {


	 // this will find the duration of segment of audio in stream
	 // make use of stream and windowing techniqes, and based on correlation, it compute the max macth locations

         duration = t2- t1 // t2 and t1 are best macthed locations.

}




void setExtractorDefaultOptions(Pool &options) {
  options.set("outputFrames", false);
  options.set("outputFormat", "json");
  options.set("requireMbid", false);
  options.set("indent", 4);

  options.set("highlevel.inputFormat", "json");
}


void setExtractorOptions(const std::string& filename, Pool& options) {
  if (filename.empty()) return;

  Pool opts;
  Algorithm * yaml = AlgorithmFactory::create("YamlInput", "filename", filename);
  yaml->output("pool").set(opts);
  yaml->compute();
  delete yaml;
  options.merge(opts, "replace");
}


void mergeValues(Pool& pool, Pool& options) {
  // NOTE:
  // - no check for if descriptors with the same names as the ones asked to
  //   merge exist already
  // - all descriptors to be merged are expected to be strings
  // TODO implement a method in Pool to detect the type of a descriptor given its name

  string mergeKeyPrefix = "mergeValues";
  vector<string> keys = options.descriptorNames(mergeKeyPrefix);

  for (int i=0; i<(int) keys.size(); ++i) {
    keys[i].replace(0, mergeKeyPrefix.size()+1, "");
    pool.set(keys[i], options.value<string>(mergeKeyPrefix + "." + keys[i]));
  }
}


void outputToFile(Pool& pool, const string& outputFilename, Pool& options) {

  cerr << "Writing results to file " << outputFilename << endl;
  int indent = (int)options.value<Real>("indent");

  string format = options.value<string>("outputFormat");
  Algorithm* output = AlgorithmFactory::create("YamlOutput",
                                               "filename", outputFilename,
                                               "doubleCheck", true,
                                               "format", format,
                                               "writeVersion", false,
                                               "indent", indent);
  output->input("pool").set(pool);
  output->compute();
  delete output;
}


#endif
