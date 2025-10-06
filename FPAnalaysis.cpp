/*

   1.read curent segment thread, this will read cuurent segment every time and keeps its feature map as and save it, and if maps not matches with, 
   1. thread read map, will read every 10 maps, 

   1. coputesegment is main function, which runs under ma therad, 

   2. other therad that read 10 frames and keeps the features of 10 frames in queue, queeu of frames..and once done it will invokes main compute segment therad to process and perfrom matcrhing...


   3. there may one more therad that reads all the frames of cuurnet maps and put all frames in som queue and invoke compute_segment for prefroming matching...

   4 . currnety we have signle theraed architecture where main threads for every frames in a  key of cuurnet database map, compares the 10 frames with every key of currnet database map, if any key matches then returns,

     Drwa back is , if the data base is huge then this programs may takes high 

 * Author: mahesh.singh@multitvsolution.com
 * Dated :  2019-20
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
#include <exception>
#include "FPAnalaysis.h"

//#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NORMALIZE  1e10
#define MAXINTEGER_LIMIT  4  //756566
#define FEATURE_DIM  13
#define FRAME_COUNT  5000
//#define WRITE_FILE 1000

#define COMPARE_THRESHOLD  2
#define FRAMESHOT  4 //10
#define READ_FILE 1001
#define LPC_ENABLE 1002
#define CHOROMA_ENBALE 1003


//#define  LOG_ENBALE 100
//#define LOG_ENABLE  2002
typedef std::vector<Real> Vectors1d;
typedef std::vector<Vectors1d> Vectors2d;
typedef std::map<int, Vectors2d> MapOf2dVectors;

typedef vector<Real> FeatureV;
typedef vector<FeatureV> Feature2D;
typedef vector<int,Feature2D> Feature3D;
typedef map<int,Feature2D > MapFeatureT;



FPAnalaysis::FPAnalaysis(int argc ,char *argv[]) {

	if (argc != 4) {
		cout << "Error: incorrect number of arguments." << endl;
		cout << "Usage: " << argv[0] << " audio_input yaml_output" << endl;
		//creditLibAV();
		exit(1);
	}

	audioFilename = argv[1];
	outputFilename1 = argv[2];
	datafilename = argv[3];
        outputFilename = "x.yml";
	window_length = WINDOW_LENGTH;
	sub_window_len = SUB_WINDOW_LENGTH; 
	frameCountoffset = 0;
	matchedTSframeIndex = -100;
	total_frame = 0;
	matched_key = -100;
	loc_offset = 0;
	//open file in readmode.
#ifdef READ_FILE
	int vlaue = 0;
	int begin;
	int end;
	//    std::ifstream infile;
	//infile.open(infile);

	infile.open(datafilename, std::ios::in | std::ifstream::binary);

	if (!infile.is_open()) {
		throw std::runtime_error("failed to  construct due mfcc file");
	}  

	assert (!infile.fail( )); 
	infile.seekg ( 0, ios::beg);

#ifdef MELBANDS

      infile2.open("melbandDb", std::ios::in | std::ifstream::binary);

	if (!infile2.is_open()) {
		throw std::runtime_error("failed to construct due lpc file");
	}  

	assert (!infile2.fail( )); 
	infile2.seekg ( 0, ios::beg);

#endif

#ifdef LPC_ENABLE

      infile1.open("lpcCoeffDb", std::ios::in | std::ifstream::binary);

	if (!infile1.is_open()) {
		throw std::runtime_error("failed to construct due lpc file");
	}  

	assert (!infile1.fail( )); 
	infile1.seekg ( 0, ios::beg);



#endif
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


	sampleRate = 8000;
	frameSize = 2048;
	hopSize = 1024;
        CutOffFreq = 200; //20 to 3000  //hz
        bw         = 2000;  //hz


	ms1 = sampleRate/1000;
	frame_ms = frameSize/ms1;

	minLpcThresh = FLT_MAX;
        minMfccThresh = FLT_MAX;
#if 1
	// register the algorithms in the factory(ies)
	essentia::init();

	curFrameCount = 0;  

	// factory = standard::AlgorithmFactory::instance();

	//Algorithm* output = AlgorithmFactory::create("YamlOutput", 
	//                                           "filename", outputFilename);
	audio = AlgorithmFactory::create("MonoLoader",
			"filename", audioFilename,
			"sampleRate", sampleRate);
#ifdef BPFILTER
        bpf   =  AlgorithmFactory::create("BandPass",
		                   "sampleRate",sampleRate,
				   "cutoffFrequency", CutOffFreq,
				   "bandwidth", bw);
#endif


#ifdef MELBANDS

  melBands = AlgorithmFactory::create("MelBands",
                                       "sampleRate", sampleRate,
		                               "numberBands", MELBAND_DIM,
		                               "lowFrequencyBound", 0,
		                               "highFrequencyBound", sampleRate/2);

//  Algorithm* rd       = factory.create("RhythmTransform",
//				                       "frameSize", rmsFrameSize,
//				                       "hopSize", rmsHopSize);


#endif



#ifdef AUDIO_WR

   audioWriter = AlgorithmFactory::create("MonoWriter",
                                     "filename", outputFilename1,
                                      "format", "wav",
				     "sampleRate", sampleRate
				     );

  
#endif



	fc    =  AlgorithmFactory::create("FrameCutter",
			"frameSize", frameSize,
			"hopSize", hopSize);

#ifdef CHROMA_ENABLE
       chromaPrinter = factory.create("Chromaprinter",
                                            "maxLength", chromaprintDuration,
                                            "sampleRate", sampleRate);
#endif

	w     =  AlgorithmFactory::create("Windowing",
			"type", "blackmanharris62");

#ifdef LPC_ENABLE	
 	lp = AlgorithmFactory::create("LPC");
#endif
	spec  =  AlgorithmFactory::create("Spectrum");
	mfcc  =  AlgorithmFactory::create("MFCC");
	Ymloutput = AlgorithmFactory::create("YamlOutput",
			"filename", outputFilename);
	// setting the audio buffers.
	audio->output("audio").set(audioBuffer); // output the audio to audio buffer.
#ifdef BPFILTER
        bpf->input("signal").set(audioBuffer);
        bpf->output("signal").set(audioBuffer2);
#endif


#ifdef CHROMA_ENABLE

  chromaPrinter->input("signal").set(audioBuffer);
  chromaPrinter->output("fingerprint").set(chromaprint);
 #endif	
	//"input"<[monoloader]>"audio"-----> "signal">[framecutter]>"frame"-------"frame">[window]>"frame"------>..
	// input pad signal will read data from audioBUffer.

	fc->input("signal").set(audioBuffer2);  // 

	// FrameCutter -> Windowing -> Spectrum

	//  vector<Real> agg_feature;

	fc->output("frame").set(frame); // output the data from output pad name frame, into frame buffer. 

	w->input("frame").set(frame);

	w->output("frame").set(windowedFrame);

#ifdef LPC_ENABLE 
	lp->input("frame").set(windowedFrame);
#endif
	spec->input("frame").set(windowedFrame);

	// Spectrum -> MFCC
	//  vector<Real> spectrum, mfccCoeffs, mfccBands;
#ifdef LPC_ENABLE
	lp->output("lpc").set(lpc);
	lp->output("reflection").set(reflection);

#endif
	spec->output("spectrum").set(spectrum);
	mfcc->input("spectrum").set(spectrum);

#ifdef MELBANDS
	// set melbands:
	melBands->input("spectrum").set(spectrum);
	melBands->output("bands").set(melbands);
#endif


	mfcc->output("bands").set(mfccBands);
	mfcc->output("mfcc").set(mfccCoeffs);

	/////////// STARTING THE ALGORITHMS //////////////////
	cout << "-------- start processing " << audioFilename << " --------" << endl;

	//audio->compute();

	cout << "audio buffer size " << audioBuffer.size() <<endl;

	cout << "frame szie " << frame.size() <<endl;

	readonceshot(MAXINTEGER_LIMIT);
	// temp_vector.reserve(FRAME_COUNT*FEATURE_DIM); 
	// temp_vector.resize(FRAME_COUNT*FEATURE_DIM);

	// fc    = factory->create("FrameCutter",
	//                              "frameSize", frameSize,
	//                            "hopSize", hopSize);

	// reading complete database.
	readmapfile();

#ifdef LPC_ENABLE
        readmapLpcfile();
#endif

#ifdef MELBANDS
        readmapMelfile();
#endif
	//displayMap(UpmapLpc);
	//getchar();
	//FrameMap.reserve(20000);
#endif

	cout <<"initilization end \n" <<endl;
}

FPAnalaysis::~FPAnalaysis() {

#ifdef CHROMA_ENABLE
       delete chromaPrinter; 
#endif
#ifdef AUDIO_WR
  delete audioWriter;
#endif


  delete audio;
#ifdef BPFILTER
   delete bpf;
#endif 
#ifdef LPC_ENABLE
   delete lp; 
#endif

  delete fc;
  delete w;
  delete spec;
  delete mfcc;
  //delete aggr;
  delete Ymloutput;

  essentia::shutdown();



}


void  FPAnalaysis::reset_buffer(void) {

     //feature2DVec.clear();
     //feature2DVec.empty();
     //mapFeature.erase(0);
#if 0  //def LOG_ENABLE

    struct tm input_tm;
    std::string formatStr;//  = "YEAR=%Y\nMON=%m\nDAY=%d\nHOUR=%H\nMIN=%M\nSEC=%S";
    size_t formatSize = strlen(formatStr) + 2;
    std::string output;//     = (char *)malloc(sizeof(char)*formatSize);

    strptime(audioFilename,"%s",&input_tm);
    strftime(output, formatSize, formatStr, &input_tm);

    printf("%s\n",output);
    free(output);
   
	cout <<"reseting buffer to make next pass of map \n";
#endif
    // audio->compute(); 

}

void FPAnalaysis::comparetwoMaps(void) { 
	//MapFeatureT const &currentMap, MapFeatureT const &searchMap) {

//	MapFeatureT const &currentMap = mapFeature;
//	MapFeatureT const &searchMap = UpmapFeature;	
#if 1
	int row_index = 0; // this is serached frame count.
	int col_index = 0;
	float diff = 0.0f;
	float sum = 0.0;
	float threshold = 0.01f;
	float thresh1 = 20;
	int frame_count = 0;
        int  searched_key;
        //int total_frame ;
	int key1,key2;
        int curMapSize = mapFeature.size();
        int SrMapSize = UpmapFeature.size(); 

	cout <<"size are " << curMapSize <<"     " << SrMapSize <<endl;

        FeatureV::const_iterator col_sr;
        Feature2D::const_iterator row_sr;
        FeatureV::const_iterator col_cur;
        Feature2D::const_iterator row_cur;
	
        FeatureV      cur_vector;
        Feature2D     cur_2dvector;

	cur_vector.resize(FEATURE_DIM);
	cur_2dvector.resize(FRAME_COUNT);

        int index = 0;
        int curFrameCount = 0;

	MapFeatureT::const_iterator current_iter, search_iter;
#if 0
	for(current_iter = currentMap.begin(); current_iter != currentMap.end(); ++current_iter)
	{
		 key1 = current_iter->first;
                 //cout <<"key 1" << key1 << "key  2"  << key2 <<endl;
		 for ( row_cur = current_iter->second.begin(); row_cur!= current_iter->second.end(); ++ row_cur) {

		      index = 0;
                      for ( col_cur = row_cur->begin(); col_cur != row_cur->end(); ++col_cur) {

			      //cout << "the vale insze first is" << *col_cur;
                              cur_vector.at(index) = *col_cur;
			      ++index;

		      }
		      //cout <<"\n";
		      cur_2dvector.push_back(cur_vector);
		      ++curFrameCount;
		 } 
	}

#endif

	cout <<"now seraching-----";

	int totalmaps = UpmapFeature.size();

	cout << "ttal map  " << totalmaps <<endl;

	int row_offset = 0;
	int map_count = 0;

#if 0 

       //displayMap(searchMap);

  for(auto ii=mapFeature.begin(); ii!=mapFeature.end(); ++ii){
	  cout <<"key is ----" << (*ii).first << "-------------------------: ";
	  //Feature2D  feature2DVec = (*ii).second;
	  //Feature2D  feature2DVec = ii->second;
          auto feature2DVec = ii->second;	

#if 1
	  for ( std::vector<std::vector<int>>::size_type i = 0; i < feature2DVec.size(); i++ )
	  {
		  for ( std::vector<int>::size_type j = 0; j < feature2DVec[i].size(); j++ )
		  {
			 // std::cout << feature2DVec[i][j] << ' ' <<"now 2d" <<endl;
                          datavector[i][j] = feature2DVec[i][j] ;
    			 // std::cout <<"data of cuurent file:   "  << datavector[i][j] << "  ";

		  }
      	          ++curFrameCount;
		  std::cout << std::endl;
	  }


#endif

   }

#endif

#if 1
       //map_count;
       search_iter =UpmapFeature.begin();
       map_count = 1;
       int i = 0;
       int j = 0;
       int row1 = 0;
       int col1 = 0;

       float data_sr = 0.0;
       float data_cr = 0.0;
       //float sum = 0.0;
       //float diff = 0.0;
       while (search_iter != UpmapFeature.end()) {
	       auto vector2d = search_iter->second;

	       i = map_count*FRAME_COUNT;
	       cout <<"row index" << i <<" vector size" << vector2d.size() << endl;
               row1 = 0;
	       frame_count = 0; 
	       while( i < vector2d.size()) {

		       sum = 0.0f;
		       for (int j = 0; j < vector2d[i].size(); ++j) {

                               //cout <<" at " << i <<" . "<< j <<"-->"<< vector2d[i][j] <<" :::  ";
                               //cout <<"\n next at " << row1 <<" . " <<j <<"-->"<<datavector[row1][j];
			       cout << vector2d[i][j] <<"    :  " << datavector[row1][j] <<"\n" ;

                               data_sr = vector2d[i][j];
                               data_cr = datavector[row1][j];

			       diff = data_sr - data_cr;
			       sum += diff*diff;
			       //something with map
		       }
	
	               cout << "sum is" << sum << endl;	       
		       if ( sum < threshold) {

			       // the no of frame match of currnet map with any map of serch map.
			       ++frame_count;
			       sum = 0.0f;

		       }

		       cout <<"next frame \n";
		       ++i;
		       ++row1;
	       }

	          
                  thresh1 = (frame_count/curFrameCount)*100;

		  cout <<"frame count  " << frame_count <<"current frame count  " << curFrameCount << "search_iter->first  " << search_iter->first << endl;
		  if (thresh1 > 90) {

			 
                      searched_key = search_iter->first;
		      total_frame = curFrameCount;
		      cout <<" breaking at searched key \n";
		      break;
		  }

	       cout << "\n\n next key" << endl;
	       cout <<endl;
               ++map_count;
               ++search_iter;
       }
        
#endif
	cout <<" searched_key" << searched_key << "total_frame" << total_frame <<endl;

#endif
}



//this has to be in one therad, where it can read 10 maps and wait to process the next....
// currently it is reading whole mp.
void FPAnalaysis::readmapMelfile(void) {

        int key;
        float value;
#ifdef LOG_ENABLE
        cout <<"reading from file \n" << endl;
#endif
	FeatureV::iterator col;
	Feature2D::iterator row;
	MapFeatureT::iterator iter_search = UpmelbMap.begin();
	
#if 1
	std::string str;
        unsigned data[4*11];
        unsigned char *ptr = NULL;
        int *ptr1 = NULL;
        int index = 0;
        int size = 0;
	// Read the next line from File untill it reaches the end.
	

	//iter_search =  mapof2dvector.begin();
        float weight1;

	int col_index = 0;
	int row_index = 0;
	int frames = 0;
	int resizeF = 1;
	//FrameMap.resize(1);
#ifdef LOG_ENABLE
                cout <<"reading from file started from file LPC DATABASE  "  << endl;
#endif

	//database file .....
	while (std::getline(infile2, str))
	{

#if 0		
		if (iter_search ==  mapof2dvector.end()) {

			cout <<"there is no map" << endl;
                       break;
		}
#endif

#if 1
		//FrameMap.resize(resizeF);

		std::stringstream ss(str); // stream to ease parsing of nodes from line
		std::string node;
                int i = 0;
                ss>> node;
                std::stringstream ss2(node);
                //int key;
                ss2>>frames;
		ss>>node;  // node for space, for every node is know by space between two value or weight... 

#ifdef LOG_ENABLE
		cout <<"no of frames are " <<frames <<endl;
#endif
		std::stringstream  ss3(node);
                //int key;
                ss3>>key;
                FrameMap[key] = frames;
                ++resizeF;
#ifdef LOG_ENABLE
		std::cout << "key in data base  is " << key <<std::endl;
#endif
		int p1 = 0;
		int p2 = 0;
                //temp_vector.resize(FRAME_COUNT*FEATURE_DIM);
		//float *dataPtr = &featureVec[0];

		 melb_search.resize(MELBAND_DIM);
#if 0

                FeatureV fvector; 
                Feature2D f2dvector;
#endif

		float threshold = 0xffff;

        	// this will get all the weight of all frames of one map in map fo database. 
		while (ss >> node) // get adjacent node on this line until end of line
		{
			std::stringstream ss2(node);//ss2(node); //stream to ease taking nodes apart
			//int key;
			ss2>>weight1;

			//cout <<"float m in" << FLT_MIN << "    " << weight1 << "weight1" << endl;
#if 0
#endif		
		       	{

				//cout <<"row index" << row_index << "col index" << col_index <<endl;
		         	//f2dvector[row_index][col_index] = weight1;
	
				melb_search.at(col_index) = weight1;
	
       				//cout <<"row " << row_index << "  col index " << col_index << " value " << weight1 << endl;

                 	        //*dataPtr = weight1;
				//cout <<"valuoe----" << weight1 << endl;
                                //++dataPtr;
			}
			++col_index;

			if (col_index % MELBAND_DIM==0) {
                            //cout <<"new row in one map  " << row_index <<"   " << col_index <<"  "<<endl;
                            col_index = 0;
			    melb2DVec_search.push_back(melb_search);
                            //feature2DVec_search.insert
                            //feature2DVec.insert(feature2DVec.begin() + row_index, feature_search) ;
                            // getchar(); 
			    ++row_index;
			}
			//  cout<<"w:   " << weight1 << " .at " <<p2 <<",";
			// temp_vector.at(p2) = weight1;
			++p2;

		}	

                 row_index = 0;
                 
       #endif

		locVSave[key] = -1;
		locInSave[key] = 0;
                //locIn.insert(locIn.begin() + key, 0);
                //locV.insert(locV.begin() + key, -1);
		freqMap[key] = 0;
	       // locIn.at(key) = 0; 
               // UpmapFeature[key] = feature2DVec_search;
	        //UpmapFeature.insert(pair(key, feature2DVec_search);	
		//++iter_search; // move to next map of file.
                UpmelbMap.insert(std::make_pair(key, melb2DVec_search ) );
		//feature2DVec_search.erase();
		//cout <<"reading next key " <<endl;
		//getchar();
	}
#endif

#ifdef LOG_ENABLE
       cout <<"reAding file is finshed \n";	
#endif
}




//this has to be in one therad, where it can read 10 maps and wait to process the next....
// currently it is reading whole mp.
void FPAnalaysis::readmapLpcfile(void) {

        int key;
        float value;
#ifdef LOG_ENABLE
        cout <<"reading from file \n" << endl;
#endif
	FeatureV::iterator col;
	Feature2D::iterator row;
	MapFeatureT::iterator iter_search = UpmapLpc.begin();
	
#if 1
	std::string str;
        unsigned data[4*11];
        unsigned char *ptr = NULL;
        int *ptr1 = NULL;
        int index = 0;
        int size = 0;
	// Read the next line from File untill it reaches the end.
	

	//iter_search =  mapof2dvector.begin();
        float weight1;

	int col_index = 0;
	int row_index = 0;
	int frames = 0;
	int resizeF = 1;
	//FrameMap.resize(1);
#ifdef LOG_ENABLE
                cout <<"reading from file started from file LPC DATABASE  "  << endl;
#endif

	//database file .....
	while (std::getline(infile1, str))
	{

#if 0		
		if (iter_search ==  mapof2dvector.end()) {

			cout <<"there is no map" << endl;
                       break;
		}
#endif

#if 1
		//FrameMap.resize(resizeF);

		std::stringstream ss(str); // stream to ease parsing of nodes from line
		std::string node;
                int i = 0;
                ss>> node;
                std::stringstream ss2(node);
                //int key;
                ss2>>frames;
		ss>>node;  // node for space, for every node is know by space between two value or weight... 

#ifdef LOG_ENABLE
		cout <<"no of frames are " <<frames <<endl;
#endif
		std::stringstream  ss3(node);
                //int key;
                ss3>>key;
                FrameMap[key] = frames;
                ++resizeF;
#ifdef LOG_ENABLE
		std::cout << "key in data base  is " << key <<std::endl;
#endif
		int p1 = 0;
		int p2 = 0;
                //temp_vector.resize(FRAME_COUNT*FEATURE_DIM);
		//float *dataPtr = &featureVec[0];

		 lpc_search.resize(LPC_DIM);
#if 0

                FeatureV fvector; 
                Feature2D f2dvector;
#endif

		float threshold = 0xffff;

        	// this will get all the weight of all frames of one map in map fo database. 
		while (ss >> node) // get adjacent node on this line until end of line
		{
			std::stringstream ss2(node);//ss2(node); //stream to ease taking nodes apart
			//int key;
			ss2>>weight1;

			//cout <<"float m in" << FLT_MIN << "    " << weight1 << "weight1" << endl;
#if 0
#endif		
		       	{

				//cout <<"row index" << row_index << "col index" << col_index <<endl;
		         	//f2dvector[row_index][col_index] = weight1;
	
				lpc_search.at(col_index) = weight1;
	
       				//cout <<"row " << row_index << "  col index " << col_index << " value " << weight1 << endl;

                 	        //*dataPtr = weight1;
				//cout <<"valuoe----" << weight1 << endl;
                                //++dataPtr;
			}
			++col_index;

			if (col_index % LPC_DIM==0) {
                            //cout <<"new row in one map  " << row_index <<"   " << col_index <<"  "<<endl;
                            col_index = 0;
			    reflec2DVec_search.push_back(lpc_search);
                            //feature2DVec_search.insert
                            //feature2DVec.insert(feature2DVec.begin() + row_index, feature_search) ;
                            // getchar(); 
			    ++row_index;
			}
			//  cout<<"w:   " << weight1 << " .at " <<p2 <<",";
			// temp_vector.at(p2) = weight1;
			++p2;

		}	

                 row_index = 0;
                 
       #endif

		locVSave[key] = -1;
		locInSave[key] = 0;
                //locIn.insert(locIn.begin() + key, 0);
                //locV.insert(locV.begin() + key, -1);
		freqMap[key] = 0;
	       // locIn.at(key) = 0; 
               // UpmapFeature[key] = feature2DVec_search;
	        //UpmapFeature.insert(pair(key, feature2DVec_search);	
		//++iter_search; // move to next map of file.
                UpmapLpc.insert(std::make_pair(key, reflec2DVec_search ) );
		//feature2DVec_search.erase();
		//cout <<"reading next key " <<endl;
		//getchar();
	}
#endif

#ifdef LOG_ENABLE
       cout <<"reAding file is finshed \n";	
#endif
}






//this has to be in one therad, where it can read 10 maps and wait to process the next....
// currently it is reading whole mp.
void FPAnalaysis::readmapfile(void) {

        int key;
        float value;
#ifdef LOG_ENABLE
        cout <<"reading from file \n" << endl;
#endif
	FeatureV::iterator col;
	Feature2D::iterator row;
	MapFeatureT::iterator iter_search = UpmapFeature.begin();
	
#if 1
	std::string str;
        unsigned data[4*11];
        unsigned char *ptr = NULL;
        int *ptr1 = NULL;
        int index = 0;
        int size = 0;
	// Read the next line from File untill it reaches the end.
	

	//iter_search =  mapof2dvector.begin();
        float weight1;

	int col_index = 0;
	int row_index = 0;
	int frames = 0;
	int resizeF = 1;
	//FrameMap.resize(1);

	//database file .....
	while (std::getline(infile, str))
	{

#if 0		
		if (iter_search ==  mapof2dvector.end()) {

			cout <<"there is no map" << endl;
                       break;
		}
#endif
#ifdef LOG_ENABLE
                cout <<"reading from file started" << endl;
#endif
#if 1
		//FrameMap.resize(resizeF);

		std::stringstream ss(str); // stream to ease parsing of nodes from line
		std::string node;
                int i = 0;
                ss>> node;
                std::stringstream ss2(node);
                //int key;
                ss2>>frames;
		ss>>node;  // node for space, for every node is know by space between two value or weight... 
#ifdef LOG_ENABLE
		cout <<"no of frames are " <<frames <<endl;
#endif
                std::stringstream  ss3(node);
                //int key;
                ss3>>key;
                FrameMap[key] = frames;
                ++resizeF;

#ifdef LOG_ENABLE
		std::cout << "key in data base  is " << key <<std::endl;
#endif
		int p1 = 0;
		int p2 = 0;
                //temp_vector.resize(FRAME_COUNT*FEATURE_DIM);
		//float *dataPtr = &featureVec[0];

		 feature_search.resize(FEATURE_DIM);
#if 0

                FeatureV fvector; 
                Feature2D f2dvector;
#endif

		float threshold = 0xffff;

        	// this will get all the weight of all frames of one map in map fo database. 
		while (ss >> node) // get adjacent node on this line until end of line
		{
			std::stringstream ss2(node);//ss2(node); //stream to ease taking nodes apart
			//int key;
			ss2>>weight1;

			//cout <<"float m in" << FLT_MIN << "    " << weight1 << "weight1" << endl;
#if 0
#endif		
		       	{

				//cout <<"row index" << row_index << "col index" << col_index <<endl;
		         	//f2dvector[row_index][col_index] = weight1;
	
				feature_search.at(col_index) = weight1;
	
       				//cout <<"row " << row_index << "  col index " << col_index << " value " << weight1 << endl;

                 	        //*dataPtr = weight1;
				//cout <<"valuoe----" << weight1 << endl;
                                //++dataPtr;
			}
			++col_index;

			if (col_index % FEATURE_DIM==0) {
                            //cout <<"new row in one map  " << row_index <<"   " << col_index <<"  "<<endl;
                            col_index = 0;
			    feature2DVec_search.push_back(feature_search);
                            //feature2DVec_search.insert
                            //feature2DVec.insert(feature2DVec.begin() + row_index, feature_search) ;
                            // getchar(); 
			    ++row_index;
			}
			//  cout<<"w:   " << weight1 << " .at " <<p2 <<",";
			// temp_vector.at(p2) = weight1;
			++p2;

		}	

                 row_index = 0;
                 
       #endif

                locIn.insert(locIn.begin() + key, 0);
	       // locIn.at(key) = 0; 
               // UpmapFeature[key] = feature2DVec_search;
	        //UpmapFeature.insert(pair(key, feature2DVec_search);	
		//++iter_search; // move to next map of file.
                UpmapFeature.insert(std::make_pair(key, feature2DVec_search ) );
		//feature2DVec_search.erase();
		//cout <<"reading next key " <<endl;
		//getchar();
	}
#endif

#ifdef LOG_ENABLE
       cout <<"reading file is finshed \n";	
#endif
}



#if 1 


// this has to be in therad, so  THIS THERAD WILL process the every 10 frames map and put in queue and and invokes the compute segment therad
// waiting for the queue to be filled, if already there is data in queue, then compute segment thread will kepp on processing.
int FPAnalaysis::readnext10(void) {

  int index = 0;
  while (index < FRAMESHOT) {

         cout <<"read 10 frames of cuurent segment \n";
        fc->compute();
        if (!frame.size() && index > FRAMESHOT) {
            break;
         }
        // if the frame is silent, just drop it and go on processing
        if (isSilent(frame)) continue;
	w->compute();
	spec->compute();
	mfcc->compute();
	feature2DVec.push_back(mfccCoeffs);
        //feature2DVec.insert(feature2DVec.begin() + offset10, mfccCoeffs) ;
        pool.add("lowlevel.mfcc", mfccCoeffs);
	++index;
   }
  
   if (mapFeature.size() > 0) {
	   cout <<"ersaing \n";
	   mapFeature.erase(0);
   }
   mapFeature.insert(std::make_pair(0, feature2DVec ) );

   displayMap(mapFeature);
   return index; // FRAMESHOT  
}


int FPAnalaysis::readonceshot(int frameshot) {
  int duration; 
  int remain = -100;
#ifdef LOG_ENBALE
  cout <<"***8read frames of cuurent segment   " << "frame.size()  " << frame.size() <<"  framehsot  " << frameshot <<endl;
#endif
  //feature2DVec.clear();
  total_frame = 0;
  
  audio->compute();
  while (true) {
  //while (total_frame < 6) {
#ifdef BPFILTER	  
         bpf->compute();
#endif

         ++total_frame;
          fc->compute();
        if (!frame.size()/* || total_frame > frameshot*/) {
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

#ifdef CHROMA_ENABLE
         chromaPrinter->compute();
#endif

        //spectrum2DVec.push_back(spectrum);
	feature2DVec.push_back(mfccCoeffs);
#ifdef LPC_ENABLE
	lpc2DVec.push_back(reflection);
#endif
#ifdef MELBANDS
     melband2Dvec.push_back(melbands);
#endif
 

#ifdef LOG_ENBALE

	cout <<"\n mfc------";
	display(mfccCoeffs);
       	
	cout <<"\n\n \n LPC-------------";
	display(reflection);

#ifdef CHROMA_ENABLE
	duration = audio.size() / sampleRate;
	std::cout << "DURATION=" << duration << std::endl;
	std::cout << "FINGERPRINT=" << chromaprint << std::endl;
#endif

#endif
        //feature2DVec.insert(feature2DVec.begin() + offset10, mfccCoeffs) ;
        pool.add("lowlevel.mfcc", mfccCoeffs);

	//if (total_frame > frameshot) {
	//    break;
	//}
	

   }
 
#ifdef AUDIO_WR
     alladuio.insert(alladuio.end(), audioBuffer2.begin(), audioBuffer2.end());
     audioBuffer2.clear();
#endif
	
#if 1 
   if (mapFeature.size() > 0) {
	   cout <<"ersaing the currnet map \n";
	   mapFeature.erase(0);
   }

#ifdef LPC_ENABLE

   if (LpcMap.size() > 0) {
           cout <<"ersaing the currnet map \n";
           LpcMap.erase(0);
   }
#endif 


#endif

   mapFeature.insert(std::make_pair(0, feature2DVec ) );
   //mapFeature[0] = feature2DVec;
   //mapSpectrum.insert(std::make_pair(0,spectrum2DVec));  
   LpcMap.insert(std::make_pair(0,lpc2DVec)); 
#ifdef MELBANDS

   melbMap.insert(std::make_pair(0,melband2Dvec)); 
#endif


#ifdef AUDIO_WR

  // write results to file
  cout << "-------- writing results to file " << outputFilename1 << " ---------" << endl;

    // write to output file
    audioWriter->input("audio").set(alladuio);
    audioWriter->compute();

#endif


#ifdef LOG_ENABLE
   cout <<"displayig fetured to be serached \n";
   displayMap(LpcMap);

   cout <<"filling the vector with total frame  " << total_frame << endl;
#endif
   filldatavector();
#ifdef LPC_ENABLE
   filllpcvector();
#endif


#ifdef MELBANDS
    fillMelBvector();
#endif


   //fillspectrumvector();
   remain = total_frame - frameshot;

   //getchar();
   //total_frame = 0;
   return remain; // FRAMESHOT  
}


int FPAnalaysis::fillspectrumvector(void) {

#if 1 
	//displayMap(searchMap);

	for(auto ii=mapSpectrum.begin(); ii!=mapSpectrum.end(); ++ii){
		//cout <<"key is -currnet map to be serached---" << (*ii).first << "  ";
		//Feature2D  feature2DVec = (*ii).second;
		//Feature2D  feature2DVec = ii->second;
		auto feature2DVec = ii->second;	
#if 1
		for ( std::vector<std::vector<int>>::size_type i = 0; i < feature2DVec.size(); i++ )
		{
			for ( std::vector<int>::size_type j = 0; j < feature2DVec[i].size(); j++ )
			{
				// std::cout << feature2DVec[i][j] << ' ' <<"now 2d" <<endl;
				spectrumvector[i][j] = feature2DVec[i][j] ;
				//std::cout << datavector[i][j] <<" ";

			}
			++curFrameCount;
			//std::cout << std::endl;
		}


#endif

	}

#endif




}

 
int FPAnalaysis::fillMelBvector(void) {

#if 1 
	//displayMap(searchMap);

#ifdef LOG_ENABLE 

	    cout <<" lpc vector coeefienct " <<endl;
#endif
	for(auto ii=melbMap.begin(); ii!=melbMap.end(); ++ii){
		//cout <<"key is -currnet lpcccccc to be serached---" << (*ii).first << "  ";
		//Feature2D  feature2DVec = (*ii).second;
		//Feature2D  feature2DVec = ii->second;
		auto feature2DVec = ii->second;	
#if 1
		for ( std::vector<std::vector<int>>::size_type i = 0; i < feature2DVec.size(); i++ )
		{
			for ( std::vector<int>::size_type j = 0; j < feature2DVec[i].size(); j++ )
			{
				// std::cout << feature2DVec[i][j] << ' ' <<"now 2d" <<endl;
				melBvector[i][j] = feature2DVec[i][j] ;

#ifdef LOG_ENABLE				
				std::cout << melBvector[i][j] <<" ";
#endif
			}
			++curFrameCount;
			//std::cout << std::endl;
		}


#endif

	}

#endif

}


 
int FPAnalaysis::filllpcvector(void) {

#if 1 
	//displayMap(searchMap);

#ifdef LOG_ENABLE 

	    cout <<" lpc vector coeefienct " <<endl;
#endif
	for(auto ii=LpcMap.begin(); ii!=LpcMap.end(); ++ii){
		//cout <<"key is -currnet lpcccccc to be serached---" << (*ii).first << "  ";
		//Feature2D  feature2DVec = (*ii).second;
		//Feature2D  feature2DVec = ii->second;
		auto feature2DVec = ii->second;	
#if 1
		for ( std::vector<std::vector<int>>::size_type i = 0; i < feature2DVec.size(); i++ )
		{
			for ( std::vector<int>::size_type j = 0; j < feature2DVec[i].size(); j++ )
			{
				// std::cout << feature2DVec[i][j] << ' ' <<"now 2d" <<endl;
				lpcvector[i][j] = feature2DVec[i][j] ;

#ifdef LOG_ENABLE				
				std::cout << lpcvector[i][j] <<" ";
#endif
			}
			++curFrameCount;
			//std::cout << std::endl;
		}


#endif

	}

#endif

}

 

int FPAnalaysis::filldatavector(void) {

#if 1 
	//displayMap(searchMap);

	for(auto ii=mapFeature.begin(); ii!=mapFeature.end(); ++ii){
		//cout <<"key is -currnet map to be serached---" << (*ii).first << "  ";
		//Feature2D  feature2DVec = (*ii).second;
		//Feature2D  feature2DVec = ii->second;
		auto feature2DVec = ii->second;	
#if 1
		for ( std::vector<std::vector<int>>::size_type i = 0; i < feature2DVec.size(); i++ )
		{
			for ( std::vector<int>::size_type j = 0; j < feature2DVec[i].size(); j++ )
			{
				// std::cout << feature2DVec[i][j] << ' ' <<"now 2d" <<endl;
				datavector[i][j] = feature2DVec[i][j] ;
				//std::cout << datavector[i][j] <<" ";

			}
			++curFrameCount;
			//std::cout << std::endl;
		}


#endif

	}

#endif




}

   

int FPAnalaysis::readnextshot(int frameshot) {

  int remain = -100;

  cout <<"read frames of cuurent segment   " << frameshot <<endl;
  feature2DVec.clear();

  while (true) {

         ++total_frame;
          fc->compute();
        if (!frame.size() || total_frame > frameshot) {
            break;
         }
        // if the frame is silent, just drop it and go on processing
        if (isSilent(frame)) continue;
	w->compute();
	spec->compute();
	mfcc->compute();
	feature2DVec.push_back(mfccCoeffs);
        //feature2DVec.insert(feature2DVec.begin() + offset10, mfccCoeffs) ;
        pool.add("lowlevel.mfcc", mfccCoeffs);
   }
  
   if (mapFeature.size() > 0) {
	   cout <<"ersaing the currnet map \n";
	   mapFeature.erase(0);
   }
   mapFeature.insert(std::make_pair(0, feature2DVec ) );

   displayMap(mapFeature);

   remain = total_frame - frameshot;

   //total_frame = 0;
   return remain; // FRAMESHOT  
}


// compare 10 frames of currnet database map with read maps. 
int FPAnalaysis::compareFramesViolation(int frameCnt, Feature2D &vector2d ) {

#if 1
	int row_index = 0; // this is serached frame count.
	int col_index = 0;
	float diff = 0.0f;
	float sum = 0.0;
	float threshold = 0.01f;
	float thresh1 = 20;
	int frame_count = 0;
	int  searched_key;
	int key1,key2;
        //MapFeatureT &currentMap;
        //MapFeatureT &searchMap;  

	int curMapSize = mapFeature.size();
	int SrMapSize = UpmapFeature.size(); 
	cout <<"comparing two maps of size size are " << curMapSize <<"     " << SrMapSize <<endl;

	FeatureV::const_iterator col_sr;
	Feature2D::const_iterator row_sr;
	FeatureV::const_iterator col_cur;
	Feature2D::const_iterator row_cur;

	FeatureV      cur_vector;
	Feature2D     cur_2dvector;

	cur_vector.resize(FEATURE_DIM);
	cur_2dvector.resize(FRAME_COUNT);

	int index = 0;
	MapFeatureT::const_iterator current_iter, search_iter;
	cout <<"now seraching-----";

#endif

#if 1
        int status = -100;
	int i = frameCnt;

	// 
        int row1 = matchedTSframeIndex;
         sum = 0.0;
         diff = 0.0;
	 index = i;
        float data_sr, data_cr; //sr searched , cr is currnet

	cout <<"frame offset OF THIS VECTOR 2D is " << frameCnt << "size of vector 2d "<< vector2d.size() <<endl;
	if ( frameCnt >= vector2d.size() ) {

	}
	// ONLY 10 FRAMES
	//while( index < FRAMESHOT/* vector2d.size()*/) {
        while( i < vector2d.size()) {

		sum = 0.0f;
		for (int j = 0; j < vector2d[i].size(); ++j) {

			// cout <<" at " << i <<" . "<< j <<"-->"<< vector2d[i][j] <<" :::  ";
			//cout <<"\n next at " << row1 <<" . " <<j <<"-->"<<datavector[row1][j];

			// THIS DATA VECTOR has all the frames of cuurnet segment only not all segment.
			cout << vector2d[i][j] <<"    :  " << datavector[row1][j] <<"\n" ;

			data_sr = vector2d[i][j];
			data_cr = datavector[row1][j];

			diff = data_sr - data_cr;
			sum += diff*diff;
			//something with map
		}

		cout << "sum is" << sum << endl;	       
		if ( sum < threshold) {

			// the no of frame match of currnet map with any map of serch map.
			++frame_count;
			sum = 0.0f;

		}

		cout <<"next frame \n";
		++i;
		++row1;
		++index;
	}


#endif

#endif

//	getchar();
  return frame_count;
}



// this will corrleated every consicutive 5 frames of  input segment frames with data base mapped frame .
int FPAnalaysis::corrMelb(int row , Feature2D &vector2d, int db_frameoffset) {

	float sum = 0.0f;
	float sumthresh = 0.0f;
        float cur_sum = 0.0f;
	float prv_sum = 0.0f;
	float prv_prv_sum = 0.0f;
	float data_sr;
	float data_cr;
	float diff;
	int row1 = row;
        int var_index = -100;
   
        int db_index = 0;

	int j = 0;

#ifdef LOG_ENABLE	
        cout << "find best match based on lpc coeffeient " <<endl;
	cout <<"row1 "<<row1 << "   db index  " << db_index <<"  dbframe offset    " << db_frameoffset << "sub_window_len  " << sub_window_len << endl;
#endif
        sumthresh = 0.0f;
        float minimum_sum = 0.0f;	
	// window lenth may 5 frames for now.
	while (row1  < (sub_window_len + row)) {

                //inputptr = datavector[row1][j] ;

		j = 0;
		sum = 0.0f;
		while ( j < MELBAND_DIM) {

#ifdef LOG_ENABLE
			cout << vector2d[db_index + db_frameoffset][j] <<"    :  " << melBvector[row1][j] <<"\n" ;
#endif

			data_sr = vector2d[db_index + db_frameoffset][j];
			data_cr = melBvector[row1][j];

			diff = data_sr - data_cr;
			sum += diff*diff;

			++j;
	
		}


                  sum = sum/MELBAND_DIM;
		  
                  sumthresh += sum;// + cur_sum + prv_sum + prv_prv_sum;

		  //cout << sumthresh <<"    " << sum << "  " << cur_sum << "  " << prv_sum << "  " << prv_prv_sum <<endl;
		  prv_prv_sum = prv_sum;
		  prv_sum = cur_sum;
		  cur_sum = sum;

		  sum = 0.0f;
		  //sumthresh = sumthresh/4.0;
                  //cout << sumthresh <<"    " <<endl;

#if 0
		  //cout <<"correlation sum " << sumthresh <<endl;
		  if ( sumthresh < 0.01f) {
		        var_index = db_index;	  
			cout <<" index matched  " << var_index <<endl;
                        break;
		  }
#endif


		  //getchar();
             ++db_index;
	     ++row1;

	}

        sumthresh = sumthresh*MAX_NORMALIZE;
       
       #if 0 

        if (sub_window_len > 0) {
	   sumthresh = sumthresh/sub_window_len;

           sumthresh = sqrt(sumthresh + 0.0001);
	} else {
            sumthresh = THRESHBOUNDMELB + 1000000;
	}

#endif

#ifdef LOG_ENABLE

        cout << "threshold of MELB " << sumthresh << endl;
#endif

	if ( minMelbThresh > sumthresh) {
             minMelbThresh = sumthresh;
	     //cout << "minim melb " << minMelbThresh << endl;
	}

        if (sumthresh < THRESHBOUNDMELB) {

		var_index = row;
#ifdef LOG_ENABLE
		cout << "row index or frame no  of lpc is " << var_index << endl; 
#endif

	}


#ifdef LOG_ENBALE
        cout << "sumthresho for the window " << row << " sum threshd  " << sumthresh <<endl;
#endif
	sumthresh = 0.0f;

	//getchar();
	return var_index;
}





// this will corrleated every consicutive 5 frames of  input segment frames with data base mapped frame .
int FPAnalaysis::corrLpc(int row , Feature2D &vector2d, int db_frameoffset) {

	float sum = 0.0f;
	float sumthresh = 0.0f;
        float cur_sum = 0.0f;
	float prv_sum = 0.0f;
	float prv_prv_sum = 0.0f;
	float data_sr;
	float data_cr;
	float diff;
	int row1 = row;
        int var_index = -100;
   
        int db_index = 0;

	int j = 0;

#ifdef LOG_ENABLE	
        cout << "find best match based on lpc coeffeient " <<endl;
	cout <<"row1 "<<row1 << "   db index  " << db_index <<"  dbframe offset    " << db_frameoffset << "sub_window_len  " << sub_window_len << endl;
#endif
        sumthresh = 0.0f;
        float minimum_sum = 0.0f;	
	// window lenth may 5 frames for now.
	while (row1  < (sub_window_len + row)) {

                //inputptr = datavector[row1][j] ;

		j = 0;
		sum = 0.0f;
		while ( j < LPC_DIM) {

#ifdef LOG_ENABLE
			cout << vector2d[db_index + db_frameoffset][j] <<"    :  " << lpcvector[row1][j] <<"\n" ;
#endif

			data_sr = vector2d[db_index + db_frameoffset][j];
			data_cr = lpcvector[row1][j];

			diff = data_sr - data_cr;
			sum += diff*diff;

			++j;
	
		}


                  sum = sum/LPC_DIM;
		  
                  sumthresh += sum;// + cur_sum + prv_sum + prv_prv_sum;

		  //cout << sumthresh <<"    " << sum << "  " << cur_sum << "  " << prv_sum << "  " << prv_prv_sum <<endl;
		  prv_prv_sum = prv_sum;
		  prv_sum = cur_sum;
		  cur_sum = sum;

		  sum = 0.0f;
		  //sumthresh = sumthresh/4.0;
                  //cout << sumthresh <<"    " <<endl;

#if 0
		  //cout <<"correlation sum " << sumthresh <<endl;
		  if ( sumthresh < 0.01f) {
		        var_index = db_index;	  
			cout <<" index matched  " << var_index <<endl;
                        break;
		  }
#endif


		  //getchar();
             ++db_index;
	     ++row1;

	}

        

        if (sub_window_len > 0) {
	   sumthresh = sumthresh/sub_window_len;

           sumthresh = sqrt(sumthresh + 0.0001);
	} else {
            sumthresh = THRESHBOUNDLPC + 1000000;
	}
#ifdef LOG_ENABLE

        cout << "threshold of lpc " << sumthresh << endl;
#endif

	if ( minLpcThresh > sumthresh) {
             minLpcThresh = sumthresh;

	      //cout << "*****minim lpc " << minLpcThresh << endl;
	}

        if (sumthresh < THRESHBOUNDLPC) {

		var_index = row;
#ifdef LOG_ENABLE
		cout << "row index or frame no  of lpc is " << var_index << endl; 
#endif

	}


#ifdef LOG_ENBALE
        cout << "sumthresho for the window " << row << " sum threshd  " << sumthresh <<endl;
#endif
	sumthresh = 0.0f;

	//getchar();
	return var_index;
}





// this will corrleated every consicutive 5 frames of  input segment frames with data base mapped frame .
int FPAnalaysis::correlations(int row , Feature2D &vector2d, int db_frameoffset) {

	float sum = 0.0f;
	float sumthresh = 0.0f;
        float cur_sum = 0.0f;
	float prv_sum = 0.0f;
	float prv_prv_sum = 0.0f;
	float data_sr;
	float data_cr;
	float diff;
	int row1 = row;
        int var_index = -100;
   
        int db_index = 0;

	int j = 0;

#ifdef LOG_ENABLE
        //cout << "finding best match based on MFCC  " <<endl;
	//cout <<"row1 "<<row1 << "   db index  " << db_index <<"  dbframe offset    " << db_frameoffset << endl;
#endif
        sumthresh = 0.0f;
        float minimum_sum = 0.0f;	
	// window lenth may 5 frames for now.
	while (row1  < (sub_window_len + row)) {

                //inputptr = datavector[row1][j] ;

		j = 0;
		sum = 0.0f;
		while ( j < FEATURE_DIM) {

#ifdef LOG_ENABLE			
			//cout << vector2d[db_index + db_frameoffset][j] <<"    :  " << datavector[row1][j] <<"\n" ;
#endif
			data_sr = vector2d[db_index + db_frameoffset][j];
			data_cr = datavector[row1][j];

			diff = data_sr - data_cr;
			sum += diff*diff;

			++j;
	
		}

	          sum = sum/FEATURE_DIM;	  
                  sumthresh += sum;// + cur_sum + prv_sum + prv_prv_sum;

		  //cout << sumthresh <<"    " << sum << "  " << cur_sum << "  " << prv_sum << "  " << prv_prv_sum <<endl;
		  prv_prv_sum = prv_sum;
		  prv_sum = cur_sum;
		  cur_sum = sum;

		  sum = 0.0f;
		  //sumthresh = sumthresh/4.0;
                  //cout << sumthresh <<"    " <<endl;

#if 0
		  //cout <<"correlation sum " << sumthresh <<endl;
		  if ( sumthresh < 0.01f) {
		        var_index = db_index;	  
			cout <<" index matched  " << var_index <<endl;
                        break;
		  }
#endif


		  //getchar();
             ++db_index;
	     ++row1;

	}


       
	sumthresh = sumthresh/sub_window_len;
        sumthresh = sqrt(sumthresh + 0.0001);


#ifdef LOG_ENABLE

        cout << "threshold of MFCC coeff  " << sumthresh << endl;
#endif

        if (minMfccThresh > sumthresh) {
            minMfccThresh = sumthresh;
            //cout <<"minimum MFCC thresh " << minMfccThresh <<endl;

	}	

        if (sumthresh < THRESHBOUND) {

		var_index = row;
#ifdef LOG_ENABLE

        cout << "frame no in mfcc  " << var_index << endl;
#endif
	}
#ifdef LOG_ENBALE
      //  cout << "sumthresho for the window " << row << " sum threshd  " << sumthresh <<endl;
#endif
	sumthresh = 0.0f;

	//getchar();
	return var_index;
}




//vector2d is frame of map, database map
int FPAnalaysis::correlateFramesLpcMelb( int  row, Feature2D &vector2d , Feature2D &vector2dlpc,  Feature2D &vector2dmelb, int db_frameoffset) {

      int offset_row = -100;
      int rowIndex = row;
      // 20 frames window lenth
       window_frames = total_frame/window_length;
       int index1 = 0;
       int var_index2 = -100;
       int var_index1 = -100;
       int var_index3 = -100;
       int diffIndex = 0;

        //minMelbThresh = 
        minLpcThresh = FLT_MAX;
        minMfccThresh = FLT_MAX;
        minMelbThresh = FLT_MAX;

       //cout <<"window length  " << window_length <<endl;
       while ( index1 < window_length) {

                   // inputPtr = datavector[row];

                    // find least vraince index of this input frame with any of the mapped frames.
		    // this var index is index of mapped frames which maps to currnet datavector frames
		    // most probalaby var index is start of any mapped frames in a key of map 
	           var_index1 = correlations(rowIndex, vector2d, db_frameoffset);
#ifdef LPC_ENABLE
		   var_index2 = corrLpc(rowIndex, vector2dlpc, db_frameoffset);
#endif

#ifdef MELBANDS
                   var_index3 = corrMelb(rowIndex,vector2dmelb, db_frameoffset);
#endif

		  if (var_index1 >= 0) {

			     cout << "passing 5 " << minMelbThresh << "  " << minLpcThresh << "  " << minMfccThresh <<endl;
                        offset_row = rowIndex;
		   }else  if (var_index2 >= 0) {
			     cout << "passing 4 " << minMelbThresh << "  " << minLpcThresh << "  " << minMfccThresh <<endl;
                        offset_row = rowIndex;
		   } else  if (var_index3 >= 0) {
			     cout << "passing 3 " << minMelbThresh << "  " << minLpcThresh << "  " << minMfccThresh <<endl;
                        offset_row = rowIndex;
		   } else   if ( (minMelbThresh < THRESHBOUNDMELB1) && (minLpcThresh > THRESHBOUNDLPC1) ) {
                      offset_row = rowIndex; 
		        cout << "passing 2 " << minMelbThresh << "  " << minLpcThresh << "  " << minMfccThresh <<endl;
                    } else  if (((      minMelbThresh > THRESHBOUNDMELB1) && (minMelbThresh < THRESHBOUNDMELB2))
			 &&  ((minLpcThresh > THRESHBOUNDLPC1) && (minLpcThresh < THRESHBOUNDLPC2))
			 && (minMfccThresh <THRESHBOUND2) ) {

			 cout << "passing 1 " << minMelbThresh << "  " << minLpcThresh << "  " << minMfccThresh <<endl;
                       offset_row = rowIndex;
                  } else {
                       
			 //cout << "not passing  " << minMelbThresh << "  " << minLpcThresh << "  " << minMfccThresh <<endl; 

			  
		  }

		  if (offset_row >= 0) {
                       break;
		  }
#if 0
                   if (var_index1 >= 0) {

			     cout << "passing 5 " << minMelbThresh << "  " << minLpcThresh << "  " << minMfccThresh <<endl;
                        offset_row = rowIndex;
                         break;
		   } 
                   if (var_index2 >= 0) {
			     cout << "passing 4 " << minMelbThresh << "  " << minLpcThresh << "  " << minMfccThresh <<endl;
                        offset_row = rowIndex;
                         break;
		   }
                   if (var_index3 >= 0) {
			     cout << "passing 3 " << minMelbThresh << "  " << minLpcThresh << "  " << minMfccThresh <<endl;
                        offset_row = rowIndex;
                         break;
		   }

                 //if (minlpc > 0.1510 && mebl < 500); true and break

                 if ( (minMelbThresh < THRESHBOUNDMELB1) && (minLpcThresh > THRESHBOUNDLPC1) ) {
                      offset_row = rowIndex; 
		        cout << "passing 2 " << minMelbThresh << "  " << minLpcThresh << "  " << minMfccThresh <<endl;
		      break;
                    } 


                 if (((      minMelbThresh > THRESHBOUNDMELB1) && (minMelbThresh < THRESHBOUNDMELB2))
			 &&  ((minLpcThresh > THRESHBOUNDLPC1) && (minLpcThresh < THRESHBOUNDLPC2))
			 && (minMfccThresh <THRESHBOUND2) ) {

			 cout << "passing 1 " << minMelbThresh << "  " << minLpcThresh << "  " << minMfccThresh <<endl;
                       offset_row = rowIndex;
		       break; 
                  }
#endif



//		 if ((minMelbThresh > THRESHBOUNDMELB1) && ( THRESHBOUND1 < minMfccThresh < THRESHBOUND2)) {
//			 offset_row = rowIndex;
//		 }

    // float minLpcThresh;
    // float minMfccThresh;
    // float minMelbThresh;


                   diffIndex = var_index1 - var_index2;
#ifdef LOG_ENABLE  
                  cout << " diffIndex     " << diffIndex << "lpc index  " << var_index2 << " mfcc index  " << var_index1 <<endl;
#endif

		   ++rowIndex;
                   ++index1;
       }

      return offset_row;


}





//vector2d is frame of map, database map
int FPAnalaysis::correlateFramesLpc( int  row, Feature2D &vector2d , Feature2D &vector2dlpc,  int db_frameoffset) {

      int offset_row = -100;
      int rowIndex = row;
      // 20 frames window lenth
       window_frames = total_frame/window_length;
       int index1 = 0;
       int var_index2 = -100;
       int var_index1 = -100;
       int diffIndex = 0;

       //cout <<"window length  " << window_length <<endl;
       while ( index1 < window_length) {

                   // inputPtr = datavector[row];

                    // find least vraince index of this input frame with any of the mapped frames.
		    // this var index is index of mapped frames which maps to currnet datavector frames
		    // most probalaby var index is start of any mapped frames in a key of map 
	           var_index1 = correlations(rowIndex, vector2d, db_frameoffset);
#ifdef LPC_ENABLE
		   var_index2 = corrLpc(rowIndex, vector2dlpc, db_frameoffset);
#endif

                   if (var_index1 >= 0) {
                        offset_row = rowIndex;
                         break;
		   }
                   if (var_index2 >= 0) {
                        offset_row = rowIndex;
                         break;
		   }

                   diffIndex = var_index1 - var_index2;
#ifdef LOG_ENABLE  
                  cout << " diffIndex     " << diffIndex << "lpc index  " << var_index2 << " mfcc index  " << var_index1 <<endl;
#endif

		   ++rowIndex;
                   ++index1;
       }

      return offset_row;


}




//vector2d is frame of map, database map
int FPAnalaysis::correlateFrames( int  row, Feature2D &vector2d , int db_frameoffset) {

      int offset_row = -100;
      int rowIndex = row;
      // 20 frames window lenth
       window_frames = total_frame/window_length;
       int index1 = 0;
       int var_index = -100;

       //cout <<"window length  " << window_length <<endl;
       while ( index1 < window_length) {

                   // inputPtr = datavector[row];

                    // find least vraince index of this input frame with any of the mapped frames.
		    // this var index is index of mapped frames which maps to currnet datavector frames
		    // most probalaby var index is start of any mapped frames in a key of map 
	           var_index = correlations(rowIndex, vector2d, db_frameoffset);
                   if (var_index >= 0) {
			 offset_row = rowIndex;  
                         break;                          
		   } 

		   ++rowIndex;
                   ++index1;
       }

      return offset_row;


}




// compare 10 frames of currnet database map with read maps. 
//int FPAnalaysis::compareFrames(int frameCnt, Feature2D &vector2d ) {
int FPAnalaysis::compareFramesLpcMelb(int frameCnt,int key,  Feature2D &vector2d, Feature2D &vector2dlpc, Feature2D &vector2dlpcmelb ) {

#if 1
	int row_index = 0; // this is serached frame count.
	int col_index = 0;
	float diff = 0.0f;
	float sum = 0.0;
	float threshold = 0.01f;
	float thresh1 = 20;
	int frame_count = 0;
	int  searched_key;
	//int total_frame ;
	int key1,key2;
        //MapFeatureT &currentMap;
        //MapFeatureT &searchMap;  

	//cout <<"now seraching-----total frames "<< total_frame <<endl;;

#endif

#if 1
        int status = -100;
	int db_frameoffset = frameCnt;
	// when next time compareF camoes in picture
        int row1 = frameCountoffset;
         sum = 0.0;
         diff = 0.0;
        float data_sr, data_cr; //sr searched , cr is currnet

	//cout <<"compareFramesLpc ccomaring started  " << frameCnt << "size of vector 2d "<< vector2d.size() << "total frame   " << total_frame << endl;
	if ( frameCnt >= vector2d.size() ) {

	}
	// ONLY 10 FRAMES
	//while( index < FRAMESHOT/* vector2d.size()*/) {

	 int ts_index = 0;
	 int timeOffset = 0;
	 //data base map vector vector2.d, here total frames of cuurenet segment which need to be serached in vector2d database map
        // it will loop for al the frames in the currnet ts sgment of datavector.
     	while( ts_index < total_frame) {

		// status = correlateFrames(ts_index, vector2d, db_frameoffset);
                // status = correlateFramesLpc(ts_index, vector2d, vector2dlpc,  db_frameoffset);
                 status = correlateFramesLpcMelb(ts_index, vector2d, vector2dlpc, vector2dlpcmelb, db_frameoffset);
		if (status >= 0) {

			// this is needed for frame violataion.
			matchedTSframeIndex = status;
			matched_key = key;


                        //cout <<"updating index status  " << status << " freqMap[matched_key] " <<  freqMap[matched_key] <<endl;
			freqMap[matched_key] += 1;

			//locInSave[matched_key] = 
			//locV.at(loc_offset) = status;
			//locV.push_back(status);
			// auto it = vec.insert(vec.begin(), 3);
                       // int & numRef = locIn.at(key);
			//numRef += 1;
			 timeOffset = (int) (status*frame_ms);

                         //loc_offset = locIn.at(key);
			 loc_offset = locInSave[matched_key]; //retrive last value saved at this location.
                         locVSave[loc_offset] = timeOffset;
			 //cout <<"at location offset  " << loc_offset << "key  " << key << endl;
			 //locV.insert((locV.begin() + loc_offset), timeOffset);

			 ++loc_offset;

			  locInSave[matched_key] = loc_offset;
			 //locIn.insert(locIn.begin() + key, loc_offset);

			  loc_offset = 0;

                         // inserts 2 at front
                        //locV.insert((locV.begin() + numRef), (status*frame_ms));
			//numRef += 1;

			//++loc_offset;
			locMap.insert(std::make_pair(matched_key,locV));
			ts_index += window_length;	
                        //++ts_index;
			//cout <<" done updating index with window length " << window_length << "total_frame " << total_frame << " timeOffset " << timeOffset <<endl;

			// now this map cout or key is fine.
		}else {

			++ts_index;


		}	



		//cout <<"next frame \n";
	}



#endif

  return status;
}





// compare 10 frames of currnet database map with read maps. 
//int FPAnalaysis::compareFrames(int frameCnt, Feature2D &vector2d ) {
int FPAnalaysis::compareFramesLpc(int frameCnt,int key,  Feature2D &vector2d, Feature2D &vector2dlpc ) {

#if 1
	int row_index = 0; // this is serached frame count.
	int col_index = 0;
	float diff = 0.0f;
	float sum = 0.0;
	float threshold = 0.01f;
	float thresh1 = 20;
	int frame_count = 0;
	int  searched_key;
	//int total_frame ;
	int key1,key2;
        //MapFeatureT &currentMap;
        //MapFeatureT &searchMap;  

	//cout <<"now seraching-----total frames "<< total_frame <<endl;;

#endif

#if 1
        int status = -100;
	int db_frameoffset = frameCnt;
	// when next time compareF camoes in picture
        int row1 = frameCountoffset;
         sum = 0.0;
         diff = 0.0;
        float data_sr, data_cr; //sr searched , cr is currnet

	//cout <<"compareFramesLpc ccomaring started  " << frameCnt << "size of vector 2d "<< vector2d.size() << "total frame   " << total_frame << endl;
	if ( frameCnt >= vector2d.size() ) {

	}
	// ONLY 10 FRAMES
	//while( index < FRAMESHOT/* vector2d.size()*/) {

	 int ts_index = 0;
	 int timeOffset = 0;
	 //data base map vector vector2.d, here total frames of cuurenet segment which need to be serached in vector2d database map
        // it will loop for al the frames in the currnet ts sgment of datavector.
     	while( ts_index < total_frame) {

		// status = correlateFrames(ts_index, vector2d, db_frameoffset);
                 status = correlateFramesLpc(ts_index, vector2d, vector2dlpc,  db_frameoffset);
		if (status >= 0) {

			// this is needed for frame violataion.
			matchedTSframeIndex = status;
			matched_key = key;


                        //cout <<"updating index status  " << status << " freqMap[matched_key] " <<  freqMap[matched_key] <<endl;
			freqMap[matched_key] += 1;

			//locInSave[matched_key] = 
			//locV.at(loc_offset) = status;
			//locV.push_back(status);
			// auto it = vec.insert(vec.begin(), 3);
                       // int & numRef = locIn.at(key);
			//numRef += 1;
			 timeOffset = (int) (status*frame_ms);

                         //loc_offset = locIn.at(key);
			 loc_offset = locInSave[matched_key]; //retrive last value saved at this location.
                         locVSave[loc_offset] = timeOffset;
			 //cout <<"at location offset  " << loc_offset << "key  " << key << endl;
			 //locV.insert((locV.begin() + loc_offset), timeOffset);

			 ++loc_offset;

			  locInSave[matched_key] = loc_offset;
			 //locIn.insert(locIn.begin() + key, loc_offset);

			  loc_offset = 0;

                         // inserts 2 at front
                        //locV.insert((locV.begin() + numRef), (status*frame_ms));
			//numRef += 1;

			//++loc_offset;
			locMap.insert(std::make_pair(matched_key,locV));
			ts_index += window_length;	
                        //++ts_index;
			//cout <<" done updating index with window length " << window_length << "total_frame " << total_frame << " timeOffset " << timeOffset <<endl;

			// now this map cout or key is fine.
		}else {

			++ts_index;


		}	



		//cout <<"next frame \n";
	}



#endif

  return status;
}






// compare 10 frames of currnet database map with read maps. 
//int FPAnalaysis::compareFrames(int frameCnt, Feature2D &vector2d ) {
int FPAnalaysis::compareFrames(int frameCnt,int key,  Feature2D &vector2d ) {

#if 1
	int row_index = 0; // this is serached frame count.
	int col_index = 0;
	float diff = 0.0f;
	float sum = 0.0;
	float threshold = 0.01f;
	float thresh1 = 20;
	int frame_count = 0;
	int  searched_key;
	//int total_frame ;
	int key1,key2;
        //MapFeatureT &currentMap;
        //MapFeatureT &searchMap;  

	int curMapSize = mapFeature.size();
	int SrMapSize = UpmapFeature.size(); 
	//cout <<"comparing two maps of size size are " << curMapSize <<"     " << SrMapSize <<endl;

	FeatureV::const_iterator col_sr;
	Feature2D::const_iterator row_sr;
	FeatureV::const_iterator col_cur;
	Feature2D::const_iterator row_cur;

	FeatureV      cur_vector;
	Feature2D     cur_2dvector;

	cur_vector.resize(FEATURE_DIM);
	cur_2dvector.resize(FRAME_COUNT);

	int index = 0;
	MapFeatureT::const_iterator current_iter, search_iter;
	//cout <<"now seraching-----total frames "<< total_frame <<endl;;

#endif

#if 1
        int status = -100;
	int i = frameCnt;

	int db_frameoffset = frameCnt;
	// when next time compareF camoes in picture
        int row1 = frameCountoffset;
         sum = 0.0;
         diff = 0.0;
	 index = i;
        float data_sr, data_cr; //sr searched , cr is currnet

	//cout <<"frame offset OF THIS VECTOR 2D is " << frameCnt << "size of vector 2d "<< vector2d.size() << "total frame   " << total_frame << endl;
	if ( frameCnt >= vector2d.size() ) {

	}
	// ONLY 10 FRAMES
	//while( index < FRAMESHOT/* vector2d.size()*/) {

	 int ts_index = 0;
	 //data base map vector vector2.d, here total frames of cuurenet segment which need to be serached in vector2d database map
        // it will loop for al the frames in the currnet ts sgment of datavector.
     	while( ts_index < total_frame) {

		 status = correlateFrames(ts_index, vector2d, db_frameoffset);
#if 0
		sum = 0.0f;
		for (int j = 0; j < vector2d[i].size(); ++j) {

			// cout <<" at " << i <<" . "<< j <<"-->"<< vector2d[i][j] <<" :::  ";
			//cout <<"\n next at " << row1 <<" . " <<j <<"-->"<<datavector[row1][j];

			// THIS DATA VECTOR has all the frames of cuurnet segment only not all segment.
			cout << vector2d[i][j] <<"    :  " << datavector[row1][j] <<"\n" ;

			data_sr = vector2d[i][j];
			data_cr = datavector[row1][j];

			diff = data_sr - data_cr;
			sum += diff*diff;
			//something with map
		}


#endif


#if 0

		cout << "sum is" << sum << endl;	       
		if ( sum < threshold) {

			// the no of frame match of currnet map with any map of serch map.
			++frame_count;
			sum = 0.0f;

		}

		if (status >= 0) {
				// this is needed for frame violataion.
				matchedTSframeIndex = status;
				matched_key = databaseMapItr->first;
				freqMap[matched_key] += 1; 
				break;
				// now this map cout or key is fine.
			} 


#endif
		if (status >= 0) {
			// this is needed for frame violataion.
			matchedTSframeIndex = status;
			matched_key = key;
			freqMap[matched_key] += 1;

			//locV.at(loc_offset) = status;
			//locV.push_back(status);
			// auto it = vec.insert(vec.begin(), 3);
                       // int & numRef = locIn.at(key);
			//numRef += 1;
                         loc_offset = locIn.at(key);
                         locV.insert((locV.begin() + loc_offset), (status*frame_ms));

			 ++loc_offset;
			 locIn.insert(locIn.begin() + key, loc_offset);

			  loc_offset = 0;

                         // inserts 2 at front
                        //locV.insert((locV.begin() + numRef), (status*frame_ms));
			//numRef += 1;

			//++loc_offset;
			locMap.insert(std::make_pair(matched_key,locV));
			ts_index += window_length;	
			// now this map cout or key is fine.
		}else {

			++ts_index;


		}	



		//cout <<"next frame \n";
	}

#if 0

	if (curFrameCount >= 1) {
	    thresh1 = (frame_count/curFrameCount)*100;

	} else {

	    cout <<"there is no frames read from file " << endl;	
	    thresh1 = 0;
	}

	cout <<"frame count  " << frame_count <<"current frame count  " << curFrameCount <<  "threhold 1  " <<thresh1 <<endl;
	if (thresh1 > 90) {

		status = 0;
	}

#endif

#endif

  return status;
}



// compare 10 frames of currnet database map with read maps. 
int FPAnalaysis::compareMapFrames(int frameCnt, Feature2D &vector2d ) {

#if 1
	int row_index = 0; // this is serached frame count.
	int col_index = 0;
	float diff = 0.0f;
	float sum = 0.0;
	float threshold = 0.01f;
	float thresh1 = 20;
	int frame_count = 0;
	int  searched_key;
	int total_frame ;
	int key1,key2;
        //MapFeatureT &currentMap;
        //MapFeatureT &searchMap;  

	int curMapSize = mapFeature.size();
	int SrMapSize = UpmapFeature.size(); 
	cout <<"comparing two maps of size size are " << curMapSize <<"     " << SrMapSize <<endl;

	FeatureV::const_iterator col_sr;
	Feature2D::const_iterator row_sr;
	FeatureV::const_iterator col_cur;
	Feature2D::const_iterator row_cur;

	FeatureV      cur_vector;
	Feature2D     cur_2dvector;

	cur_vector.resize(FEATURE_DIM);
	cur_2dvector.resize(FRAME_COUNT);

	int index = 0;
	int curFrameCount = 0;
	MapFeatureT::const_iterator current_iter, search_iter;
	cout <<"now seraching-----";

#if 1 
	//displayMap(searchMap);

	for(auto ii=mapFeature.begin(); ii!=mapFeature.end(); ++ii){
		cout <<"key is ----" << (*ii).first << "-------------------------: ";
		//Feature2D  feature2DVec = (*ii).second;
		//Feature2D  feature2DVec = ii->second;
		auto feature2DVec = ii->second;	
#if 1
		for ( std::vector<std::vector<int>>::size_type i = 0; i < feature2DVec.size(); i++ )
		{
			for ( std::vector<int>::size_type j = 0; j < feature2DVec[i].size(); j++ )
			{
				// std::cout << feature2DVec[i][j] << ' ' <<"now 2d" <<endl;
				datavector[i][j] = feature2DVec[i][j] ;
				std::cout <<" "  << datavector[i][j] << "  ";

			}
			++curFrameCount;
			std::cout << std::endl;
		}


#endif

	}

#endif

#if 1
        int status = -100;
	int i = frameCnt;
        int row1 = 0;
         sum = 0.0;
         diff = 0.0;
	 index = 0;
        float data_sr, data_cr; //sr searched , cr is currnet

	cout <<"frameCnt offset is " << frameCnt << "size of vector 2d "<< vector2d.size() <<endl;
	if ( frameCnt >= vector2d.size() ) {

	}
	// ONLY 10 FRAMES
	//while( index < FRAMESHOT/* vector2d.size()*/) {
        while( index < vector2d.size()) {

		sum = 0.0f;
		for (int j = 0; j < vector2d[i].size(); ++j) {

			// cout <<" at " << i <<" . "<< j <<"-->"<< vector2d[i][j] <<" :::  ";
			//cout <<"\n next at " << row1 <<" . " <<j <<"-->"<<datavector[row1][j];

			cout << vector2d[i][j] <<"    :  " << datavector[row1][j] <<"\n" ;

			data_sr = vector2d[i][j];
			data_cr = datavector[row1][j];

			diff = data_sr - data_cr;
			sum += diff*diff;
			//something with map
		}

		cout << "sum is" << sum << endl;	       
		if ( sum < threshold) {

			// the no of frame match of currnet map with any map of serch map.
			++frame_count;
			sum = 0.0f;

		}

		cout <<"next frame \n";
		++i;
		++row1;
		++index;
	}


	if (curFrameCount >= 1) {
	    thresh1 = (frame_count/curFrameCount)*100;

	} else {

	    cout <<"there is no frames read from file " << endl;	
	    thresh1 = 0;
	}

	cout <<"frame count  " << frame_count <<"current frame count  " << curFrameCount <<  "threhold 1  " <<thresh1 <<endl;
	if (thresh1 > 90) {

		status = 0;
	}

#endif

#endif

	//getchar();
  return status;
}





int FPAnalaysis::getDataBaseMapSize(void) {

	int size;

	size = UpmapFeature.size();
	return size;
}	




int FPAnalaysis::show_startUptime(void) {



#if 0
	IndexMapT::const_iterator IapItr;
	IapItr = locMap.begin();

	//cout <<"strat up index" <<endl;

	if (locMap.size() == 0) {

		cout <<"no map exist \n";
	}
	while (IapItr != locMap.end() ) {

		cout <<"key is " << IapItr->first << "->  ";
		auto location = IapItr->second;

		vector <int> inVect = IapItr->second;
		for (unsigned j=0; j<inVect.size(); j++){
			cout << inVect[j] << "ms" << " , ";
		}

		++IapItr;
		cout <<endl;
	}

#endif


	return 0;
}


int FPAnalaysis::show_frequency(void) {

	int index1 = 0;
	int index2 = 0;
	int i = 0;
	int key = 0;
	FreqMapT::const_iterator MapItr;
	MapItr = freqMap.begin();

	while (MapItr != freqMap.end() ) {

		key = MapItr->first;
		cout << "key " << MapItr->first << "freq  " << MapItr->second <<"   ";

		i = 0;
		while ( i < MapItr->second) {
		     //index = locInSave[key];
		     cout <<" at time offset " << locVSave[i] << " ,  " ;
	             i += 1; 
		}
		++MapItr;

		cout <<endl <<endl;

	}




	return 0;
}



int FPAnalaysis::computeOffset(int key) {
	int offset = 0;
	int index = 0;

	window_length =(int)(FrameMap[key]*.95f);

	sub_window_len =(int) (window_length/4.0);

        if (sub_window_len < 1) {

            sub_window_len = 1;

         }
#ifdef LOG_ENBALE
	cout << "window lentgh " << window_length << "sub window lentgh " << sub_window_len << "frame count " << FrameMap[key] << endl;
#endif
	while ( index < key) {
		//cout <<"  key "  << key << " index  " <<index << "NO of frames in key  "<< FrameMap[key] << endl; 
		offset += FrameMap[index];

		++index;
	} 

	return offset;
}

int FPAnalaysis::computeCompleteSegment(void) {

	int status = 0;
	int key = 0;
	int row1 = 0;
	// 10 is configurable......
	//0 while ( there are still segments) {
	int compareCount = 0;

	int status_finish = -100;
	int framecount = 0;
	int i = 0;
	int map_count = 0;
	int empty_status = 0;
	int remain = 0;

	minLpcThresh = FLT_MAX;
        minMfccThresh = FLT_MAX;
        minMelbThresh = FLT_MAX;
	cout << " min lpc threshold " << minLpcThresh << "     " << minMfccThresh <<endl;
#ifdef LOG_ENBALE
	cout << "computing fingerprinting analysis" << "size of upmap feature" << UpmapFeature.size() <<endl;
#endif
	// this is nedd whene compute segment is called again and again to copute freqency of same map in data base.
	if (UpmapFeature.size() == 0) {
		empty_status = -100;
		cout <<" now there no map left in database to be macthed \n";
	        return empty_status;	
	} else {
#ifdef LOG_ENBALE
		cout <<"size of UpmapFetaure   " <<UpmapFeature.size() <<endl;
#endif
	}

       	//readnext10();  
	MapFeatureT::const_iterator databaseMapItr;
	databaseMapItr = UpmapFeature.begin(); 

#ifdef LPC_ENABLE
	MapFeatureT::const_iterator databaseLpcMapItr;
	databaseLpcMapItr = UpmapLpc.begin(); 
#endif

#ifdef MELBANDS
	MapFeatureT::const_iterator databasemelMapItr;
	databasemelMapItr = UpmelbMap.begin(); 
#endif

	status_finish = -100; 
        matched_key = -100;
	// for now tet2 has 4 frame so exp
	// iterate the data base map  , for each 10 frame map of input segment.    
	while ( databaseMapItr != UpmapFeature.end() ) {

		key = databaseMapItr->first;

#if 0
		if (key < 3) {

		    cout <<"continue for next key:   " << key << endl;

		    ++databaseMapItr;
	            continue;

		}

#endif
		framecount = FrameMap[key];  
		//i = key*framecount;

		 i = computeOffset(key);
		//cout <<"row index" << i <<" vector size" << vector2d.size() << endl;
		row1 = 0;

#ifdef LOG_ENBALE
		//frame_count = 0; 
		cout <<"getting database ADS key:-> " << key <<" total no of frame   " << framecount <<"  frame offset" <<i <<endl;
#endif
		// for every map in data base, compare the map of 10 frame of currnet segment.
		// if recheck matches, then serach ends and return the key

		//while ( matched_key < 0) 

                  	//remain = readnextshot(framecount);
#if 0	
			// get map of 10 currnet segment frames and and create map of 10 frames
			if (!(readnextshot(framecount) >= framecount))  {
				offset10 = 0;
				status_finish = 0;
				break; // break when there is no frames in cuurnet file..

			}
#endif
			offset10 += framecount; 
			// The size of this vector get changed accordig to key and map count.
			Feature2D vector2d = databaseMapItr->second;
                        Feature2D vector2dlpc = databaseLpcMapItr->second;
			Feature2D vector2dmelb = databasemelMapItr->second;
                         //cout <<"size of databaseLpcMapItr  " << vector2dlpc.size() <<endl;
			//status = compareFrames(i, key, vector2d); // if matches then try to read next 10 frames
			
			//status = compareFramesLpc(i, key, vector2d, vector2dlpc);
                        status = compareFramesLpcMelb(i, key, vector2d, vector2dlpc, vector2dmelb);
			//cout <<"before contiue compare count " << compareCount << "status   " << status << endl;
			//getchar(); 

#if 0
			// if maps matches and contune to read next 10 frames maps and matches to   cuurnet 10 feature frames of cuurnet key of map  
			if (status >= 0 && compareCount < COMPARE_THRESHOLD) {
				++compareCount;
				i += FRAMESHOT;

				cout <<"continue to compare count  " << compareCount <<" i ofset  " << i <<endl;


				continue;  

			}

			//inworst case the readnext10, will read 10 frames, until there is no matched frame found in currnet map and only then 
			//inout .ts segment file will be reset to initial state and again repeat the same process for next map.
			//and if match is found then every matched key is removed.
			cout <<"recheking -----" << "compare cunt   " << compareCount << "offset 10  " <<offset10 <<endl;
			getchar(); 
			// i is offset with respect initial postion of two 2d, from that we need to process next 10, it is exyepec
			// that i + 10, is processed in compareMapFrames.
			// rechek is need since if prevoius check fails, then cuurnet ceck on next feae frames also fials then it will loop out and
			// and move to next key, if matches here , or next few shots of 10 frames  matches then , it will return key. 
			if (compareCount >= COMPARE_THRESHOLD) {
				vector2d = databaseMapItr->second;


				status = recheckframeMatches(offset10, vector2d);

				//status is key  
				if (status >= 0) {
					matched_key = databaseMapItr->first;
					break;
					// now this map cout or key is fine.
				} else {
					break; // moves to next key
				}
			}

#endif

#if 1
			
                        // if matched d , it should break for now.
			// in second pass it can macth for next after this map is removed.
			if (status >= 0) {
				// this is needed for frame violataion.
				//matchedTSframeIndex = status;
				//matched_key = databaseMapItr->first;
				//freqMap[matched_key] += 1; 
				break;
				// now this map cout or key is fine.
			} 

#endif

			//if ( cuurent key do not contains multiple of 10 frames then break and move to next key of map) {
			// break;

			// }
			//
			//cout <<" status of macthed segment " << status <<endl;

#if 0
		if (status_finish ) {


			//break;// as there no more frames in segment to read.

		}
#endif

		//if ( rechk is true berak map iteration) {
		//	   break;// this will come out of map count;

		//}


		// expect that this reset the buffers and file.
		audio->compute();
		offset10 = 0;
		// get the next map from database
		//infile.seekg ( 0, ios::beg);
		// reset the input segment file
		// file.seek_begin(ts_segmentfile);
		//++databaseMapItr; 
		++map_count;
		++databaseMapItr;
		++databaseLpcMapItr;
                ++databasemelMapItr;	
	//cout <<"reseting the audio buffer and no of key iterated are and move to next key in database map  " << map_count << endl;
	        compareCount = 0;

		//getchar();
	}

	compareCount = 0;
	status_finish = 0;
	i = 0;

	// reset the unmap feature at given key, and find match  of the frames of cuurnet key and next audio frames
	// i is offset, that is noo of frames in currnet key , u can get no of 
	//databaseMapItr = UpmapFeature.begin() +  map_count; 
	//---------------= UpmapFeature[map_count];
	// V.insert(iterator Iter, Type element) ;
	// UpmapFeature.insert(pair();
	// mapOfWords["earth"] = 4; // Will replace the value of already added key. 
	//Feature2D  vector2d = UpmapFeature[key].;
	// Now once match found , now no of framess in database is length of or duration, but need to check the viotaion.
	// Now 
	

#if 0


	// serach is success then check for violataion) 
	// it is assumed that key will star from 0 to onward, here if key 200, it means 200 key have been traced
	int frameoffset = 0;
	int violated_frames = 0;
	// find the offset
	//matched_key = matched_key - 202;
	for ( i = 0 ; i < matched_key; ++i) {
		frameoffset += FrameMap[i];
	}

	cout <<"matched key is  " << matched_key << "frameoffset   " << frameoffset << endl;

	//data base maped updated mapped.
	Feature2D vector2d = UpmapFeature[matched_key];
	// read next 10 frames 
	violated_frames = compareFramesViolation(frameoffset, vector2d); // if matches then try to read next 10 frames

	if (violated_frames >= 0) {

		cout <<"there is violation and duration is " << violated_frames << "of key " << matched_key << endl;

	}

#endif

	// remove the key whch is found mapped and reported for its volation and extutednce. 
	if (matched_key >= 0) {
		cout <<"ersasing the key from map   "<<matched_key <<endl;
		UpmapFeature.erase(matched_key); // Erase even values
		UpmapLpc.erase(matched_key);
                UpmelbMap.erase(matched_key);
		matched_key = -100;
	       //getchar();	
	}

	// It is expected that it will turn up here , when either there is no  
#if 0


	3.  // while ( total maps and recheck is false) {

		3.1 // read 10 frames from cuurnet maps
		3.1 // if macthes , then , this map is good macth and try read next 10 frames of segment and match with next 10 frame of currnet maps,
		// if macth is gaian found then this is perfect macth and do further??
		recheck_framesMatches();
	// if recheck is true then breaks from this loop, with current map count

	3.2    else if match is not found then move to next map and proceed from 3.1

}//while end of total maps


if ( recheck is true)  {
	compute_segment_length(); 

	// check status, match bit set and segment end , then move to next segmnet
	// else if checjk status unmatch bit is set and and segment end, move to next 10 frame segment skipping step 3
	// here 10 frames of next segment are mathed with next 10 frames of currnet map and here also skip step 3 , as current map is still under process

}


} //while end of 10 frames in curent segment

} // total segments ends here.


//extend 3.1, here from 3.1 , it returns the cuurent map  count.

//  Start from cuurnet set of 10 frames of cuurnet segment and and match it with 10 frames of currnet map 
//  read 10 frames from cuurnet map and cuurent segment until segments end or current maps ends.

// if current segments ends then , read next segment, process 10 frames from cuurent map and proceed until segment ends or maps end.

//if maps end , the read next frames from current segment and map to first 10 frames of cuurnet masp. and see how many time ....
#endif

return empty_status;


}




// readnext(), has  to be in therad, so  THIS THERAD WILL process the every 10 frames map and put in queue and and invokes the compute segment therad
// waiting for the queue to be filled, if already there is data in queue, then compute segment thread will kepp on processing.

// for every 10 frame segment, check the matches in all maps of database.
// means 10 frame segment is serached in databae map .
//
// 1. case when there is no frame found in ts segment file, that macthes the data base.., how this will handle exit case.
// 2. case when is one match found , it simplay print the macth, and ofcourse it will prints 
int FPAnalaysis::computeSegment(void) {

    int status = 0;
    int key = 0;
    int row1 = 0;
   // 10 is configurable......
   //0 while ( there are still segments) {
   int compareCount = 0;
  
   int status_finish = -100;
   int framecount = 0;
   int i = 0;
   int map_count = 0;
   int empty_status = 0;
   //cout << "computing segment \n";

    // this is nedd whene compute segment is called again and again to copute freqency of same map in data base.
    if (UpmapFeature.size() == 0) {
          empty_status = -100;
          cout <<" now there no map left in database to be macthed \n";
    } else {

	 cout <<"size of UpmapFetaure   " <<UpmapFeature.size() <<endl;

    }

     
    //readnext10();  
   MapFeatureT::const_iterator databaseMapItr;
   databaseMapItr = UpmapFeature.begin(); 
 
    status_finish = -100; 
    int matched_key = -100;
   // iterate the data base map  , for each 10 frame map of input segment.    
   while ( databaseMapItr != UpmapFeature.end() && matched_key < 0) {

       key = databaseMapItr->first;
       framecount = FrameMap[key];  
       i = map_count*framecount;
       //cout <<"row index" << i <<" vector size" << vector2d.size() << endl;
       row1 = 0;
       //frame_count = 0; 
       cout <<"getting the segent key  " << key <<"no of frame   " << framecount <<"frame offset " <<i <<endl;
       //getchar();

       // for every map in data base, compare the map of 10 frame of currnet segment.
       // if recheck matches, then serach ends and return the key

       while ( matched_key < 0)  {

	       
	    // get map of 10 currnet segment frames and and create map of 10 frames
	    if (!(readnext10() >= FRAMESHOT))  {
               offset10 = 0;
               status_finish = 0;
               break; // break when there is no frames in cuurnet file..

             }

             offset10 += FRAMESHOT; 
             Feature2D vector2d = databaseMapItr->second;
            // coparing the maps from 10 frames and and current 10 frames of currnet key of the map. Make sure currnet key must contain frames
            // so status must handles it , set bits to check....
	    status = compareMapFrames(i, vector2d); // if matches then try to read next 10 frames
	  
	    cout <<"before contiue compare count \n" << compareCount << "status   " << status << endl;
	    //getchar(); 
             // if maps matches and contune to read next 10 frames maps and matches to   cuurnet 10 feature frames of cuurnet key of map  
	    if (status >= 0 && compareCount < COMPARE_THRESHOLD) {
	       ++compareCount;
               i += FRAMESHOT;
     
	       cout <<"continue to compare count  " << compareCount <<" i ofset  " << i <<endl;

               	       
	       continue;  

	     }

	     //inworst case the readnext10, will read 10 frames, until there is no matched frame found in currnet map and only then 
	     //inout .ts segment file will be reset to initial state and again repeat the same process for next map.
	     //and if match is found then every matched key is removed.
	     cout <<"recheking -----" << "compare cunt   " << compareCount << "offset 10  " <<offset10 <<endl;
	     //getchar(); 
	    // i is offset with respect initial postion of two 2d, from that we need to process next 10, it is exyepec
	    // that i + 10, is processed in compareMapFrames.
            // rechek is need since if prevoius check fails, then cuurnet ceck on next feae frames also fials then it will loop out and
            // and move to next key, if matches here , or next few shots of 10 frames  matches then , it will return key. 
	    if (compareCount >= COMPARE_THRESHOLD) {
		    vector2d = databaseMapItr->second;


		    status = recheckframeMatches(offset10, vector2d);

		    //status is key  
		    if (status >= 0) {
			    matched_key = databaseMapItr->first;
			    break;
			    // now this map cout or key is fine.
		    } else {
			    break; // moves to next key
		    }
	    }

              //if ( cuurent key do not contains multiple of 10 frames then break and move to next key of map) {
                      // break;

               // }
	       //
	      cout <<"try next 10 frames when nothing matches \n";
       }

#if 0
           if (status_finish ) {


                //break;// as there no more frames in segment to read.

             }
#endif

	   //if ( rechk is true berak map iteration) {
	   //	   break;// this will come out of map count;

	   //}

           
	   // expect that this reset the buffers and file.
	   cout <<"reseting the audio buffer " <<endl;
           audio->compute();
           offset10 = 0;
	   // get the next map from database
	   //infile.seekg ( 0, ios::beg);
	   // reset the input segment file
	   // file.seek_begin(ts_segmentfile);
	   ++databaseMapItr; 
           ++map_count;
           ++databaseMapItr;
           compareCount = 0;
   }

   compareCount = 0;
   status_finish = 0;
    i = 0;

    // reset the unmap feature at given key, and find match  of the frames of cuurnet key and next audio frames
    // i is offset, that is noo of frames in currnet key , u can get no of 
    //databaseMapItr = UpmapFeature.begin() +  map_count; 
    //---------------= UpmapFeature[map_count];
    // V.insert(iterator Iter, Type element) ;
    // UpmapFeature.insert(pair();
    // mapOfWords["earth"] = 4; // Will replace the value of already added key. 
   //Feature2D  vector2d = UpmapFeature[key].;
   // Now once match found , now no of framess in database is length of or duration, but need to check the viotaion.
   // Now 
   // serach is success then check for violataion) 
   framecount = FrameMap[key];  
   i = map_count*framecount;

   while (  (matched_key > 0) && (readnext10() != FRAMESHOT)) {
            Feature2D  vector2d =databaseMapItr->second;
	   // read next 10 frames 
	   status = compareMapFrames(i, vector2d); // if matches then try to read next 10 frames
	   if(true) {
		   ++compareCount;

	   } else {

		   break;   
	   }
   }
 
     // remove the key whch is found mapped and reported for its volation and extutednce. 
     if (matched_key > 0) {
          UpmapFeature.erase(matched_key); // Erase even values 
      }

     // It is expected that it will turn up here , when either there is no  
#if 0


   3.  // while ( total maps and recheck is false) {

          3.1 // read 10 frames from cuurnet maps
          3.1 // if macthes , then , this map is good macth and try read next 10 frames of segment and match with next 10 frame of currnet maps,
              // if macth is gaian found then this is perfect macth and do further??
                 recheck_framesMatches();
              // if recheck is true then breaks from this loop, with current map count

          3.2    else if match is not found then move to next map and proceed from 3.1

        }//while end of total maps


         if ( recheck is true)  {
             compute_segment_length(); 

             // check status, match bit set and segment end , then move to next segmnet
             // else if checjk status unmatch bit is set and and segment end, move to next 10 frame segment skipping step 3
             // here 10 frames of next segment are mathed with next 10 frames of currnet map and here also skip step 3 , as current map is still under process

          }


      } //while end of 10 frames in curent segment

    } // total segments ends here.


    //extend 3.1, here from 3.1 , it returns the cuurent map  count.

    //  Start from cuurnet set of 10 frames of cuurnet segment and and match it with 10 frames of currnet map 
    //  read 10 frames from cuurnet map and cuurent segment until segments end or current maps ends.

   // if current segments ends then , read next segment, process 10 frames from cuurent map and proceed until segment ends or maps end.

   //if maps end , the read next frames from current segment and map to first 10 frames of cuurnet masp. and see how many time ....
#endif

    return empty_status;


}



          
//, adavnace probiing---->next 10 frame from cuurnet segment and next 10 frames of cuurnet maps
//offset frame is , in 2d, where to start from, that at what offset of 2d , serach will begin.
int FPAnalaysis::recheckframeMatches(int offsetFrame,  Feature2D &vector2d) {

	//then , this map is good macth and try read next 10 frames of segment and match with next 10 frame of currnet maps,
	// if macth is gaian found then this is perfect macth and do further?? 
	// if 3 or 4 shot of consecutive 10 frames, matches then this 100% match found.
	int compareCount = 0;
        int row1;
       
        int status = -100; 
	int index = 0;
	int increment_frames = 0;// FRAMESHOT;

	cout <<"rechecking for frame macthes \n" <<endl;

	while (readnext10() != FRAMESHOT) {
	  // 
          status = compareMapFrames((offsetFrame + increment_frames), vector2d);
	   if (status > 0) {
              ++compareCount;
	   }

	   if (compareCount > COMPARE_THRESHOLD) {
		   break;
	   }


#if 0
	   // file do no have more then this maps
	   if (index > 2000) {

		   break;
	   }

#endif

	   ++index;
	   increment_frames += FRAMESHOT;
     }

    return status;

}



#if 0
FPAnalaysis:: compute_Segment_length()  {

            // read 10 frame of curent segment and 10 frame of cuurent map, and check macthes
            if match is found , contine until segment ends or maps end, and returns status_segment_end or status_maps_end.
          
            else macth is not found, then return 

   }
#endif





void FPAnalaysis::display(Vectors1d &v) {

   cout <<endl<<endl;
   for (auto i = v.begin(); i != v.end(); ++i)
         std::cout << *i << ' ';

}





void FPAnalaysis::displayMap(MapFeatureT &mapFeature) {


  unsigned j= 0;
  unsigned k = 0;
  cout << "displaying feature vector \n" <<endl;
  for(auto ii=mapFeature.begin(); ii!=mapFeature.end(); ++ii){
	  cout <<"key is ----" << (*ii).first << "-------------------------: " <<endl;
	  Feature2D  feature2DVec = (*ii).second;
#if 1
	  for ( std::vector<std::vector<int>>::size_type i = 0; i < feature2DVec.size(); i++ )
	  {
		  for ( std::vector<int>::size_type j = 0; j < feature2DVec[i].size(); j++ )
		  {
			  std::cout << feature2DVec[i][j] << "  ";
		  }
		  std::cout << std::endl;
	  }


#endif

   }

  cout <<"fonsoihed display" <<endl;

  //getchar();
}



// this has to be rewritten...
int FPAnalaysis::Process_segment(void) {

    int index = 0;
    int status = 0;
    cout << "processing ";
    readmapfile();

  //MapFeatureT mapFeature, UpmapFeature;
  //Feature2D  feature2DVec; 
  //Feature2D  feature2DVec_search;
  //FeatureV   feature_search; 

  index = 0;
  while (index < FRAME_COUNT) { // this will read segments 
 //
 //

    // compute a frame
    fc->compute();

     //cout << "index" << index <<endl;
     //cout << "frame szie " << frame.size() <<endl;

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
    mfcc->compute();
   
    feature2DVec.push_back(mfccCoeffs);

    //feature2DVec_search.push_back(feature_search);

    pool.add("lowlevel.mfcc", mfccCoeffs);


    ++index;
  }

  int size2 = mfccCoeffs.size();

  cout <<"mfccCoeffs: size " << size2 << endl; 

  mapFeature.insert(std::make_pair(0, feature2DVec ) );
 // UpmapFeature.insert(std::make_pair(0,feature2DVec_search));
   
 // readfromfile(infile, UpmapFeature);
  //readmapfile(infile, UpmapFeature, feature_search,  feature2DVec_search);
  readmapfile();
  //infile, UpmapFeature, feature_search,  feature2DVec_search);

#if 0

            cout <<"readback from file " <<endl;
             int key = 0;
	     int row_index = 0;
	     int col_index = 0;
            for (auto itr = UpmapFeature.begin(); itr !=UpmapFeature.end(); ++itr) {

                key = itr->first;
                cout << "key from new file " << key;

		row_index = 0;

                for ( auto j = itr->second.begin(); j != itr->second.end(); ++j) {

		    cout <<"reading the frame count  " << row_index <<endl;
                    for (auto k = j->begin(); k != j->end(); ++k) {

                           cout << " at " << col_index <<" is :   "<< *k << "\n";   

			   ++col_index;
                    }
		    ++row_index;
		    col_index = 0;
		    cout <<endl;

                }

              }




#endif


   comparetwoMaps();
	   //mapFeature,UpmapFeature); 
   //compareMap(mapFeature,UpmapFeature);
	  
   // agg is aggregrator, that aggregates the pool of all MFCC, frames, vectors
  // aggregrator find mean, max and mini and vrainace of all the MFCC pattaren.
  // 
  // input to agg from pool., this agg input is pool, that is set of all values 
  //aggr->input("input").set(pool);
 
  // the agregated module out is on poool named aggrPool.
  //aggr->output("output").set(aggrPool);
 
  //aggr->compute();

  // agg_feature = aggrPool.value("islowlevel.mfcc.max");
#if 1

#if 0
  const map<string, Real>& realPool = aggrPool.getSingleRealPool();
  for (map<string,Real>::const_iterator it = realPool.begin();
       it != realPool.end();
       ++it) {
    string key = it->first;
    Real data = it->second;

    //cout <<"key" << key;
    //cout <<"data" << data;
    // output.set(key, data);
    display(agg_feature);

  }
#endif

 // vector<float> variance;

#if 0
  PoolOf(Real) realPool = aggrPool.getRealPool();
  for (PoolOf(Real)::const_iterator it = realPool.begin();
       it != realPool.end();
       ++it) {
        string key = it->first;
        cout << "key is" <<key;
       	vector<Real> data = it->second;
        if (key.compare("islowlevel.mfcc.min") == 0) {
        //const vector<string>& stats =getStats(key);
      // for (int i=0; i<(int)stats.size(); ++i) {
            //if  (key == "islowlevel.mfcc.min") { 

                  display(data);
	    }

       //}

    }

#endif

#endif

  // write results to file
  cout << "-------- writing results to file " << outputFilename << " ---------" << endl;

#if 1
  // input to YamlOUtput .
  Ymloutput->input("pool").set(aggrPool);

  display(agg_feature);

  // output to file.
  Ymloutput->compute();
#endif

  return 0;
}


