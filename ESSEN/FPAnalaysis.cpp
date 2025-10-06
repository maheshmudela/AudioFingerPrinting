/*
 * edited and written by mahesh.singh@multitvsolution.com
 * Dated  2019-20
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
#include "FPAnalaysis.h"

#define FEATURE_DIM  13
#define FRAME_COUNT  50
//#define WRITE_FILE 1000

#define READ_FILE 1001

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
    creditLibAV();
    exit(1);
  }

  audioFilename = argv[1];
  outputFilename = argv[2];
  datafilename = argv[3];

  //open file in readmode.
#ifdef READ_FILE
     int vlaue = 0;
    int begin;
    int end;
//    std::ifstream infile;
      //infile.open(infile);
     infile.open(datafilename, std::ios::in | std::ifstream::binary);
     if (!infile.is_open()) {
           cout <<" failed to open" <<endl;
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
 
     
   sampleRate = 8000;
   frameSize = 2048;
   hopSize = 1024;

   ms1 = sampleRate/1000;
   frame_ms = frameSize/ms1;

#if 1
  // register the algorithms in the factory(ies)
  essentia::init();

  

   // factory = standard::AlgorithmFactory::instance();

    //Algorithm* output = AlgorithmFactory::create("YamlOutput", 
    //                                           "filename", outputFilename);
    audio = AlgorithmFactory::create("MonoLoader",
                                    "filename", audioFilename,
                                    "sampleRate", sampleRate);

    fc    =  AlgorithmFactory::create("FrameCutter",
                                    "frameSize", frameSize,
                                    "hopSize", hopSize);

     w     =  AlgorithmFactory::create("Windowing",
                                    "type", "blackmanharris62");

    spec  =  AlgorithmFactory::create("Spectrum");
    mfcc  =  AlgorithmFactory::create("MFCC");
    Ymloutput = AlgorithmFactory::create("YamlOutput",
                                               "filename", outputFilename);



  // setting the audio buffers.
  audio->output("audio").set(audioBuffer); // output the audio to audio buffer.
  
  //"input"<[monoloader]>"audio"-----> "signal">[framecutter]>"frame"-------"frame">[window]>"frame"------>..
  // input pad signal will read data from audioBUffer.

  fc->input("signal").set(audioBuffer);  // 

  // FrameCutter -> Windowing -> Spectrum

//  vector<Real> agg_feature;

  fc->output("frame").set(frame); // output the data from output pad name frame, into frame buffer. 

   w->input("frame").set(frame);

  w->output("frame").set(windowedFrame);
  spec->input("frame").set(windowedFrame);

  // Spectrum -> MFCC
//  vector<Real> spectrum, mfccCoeffs, mfccBands;

  spec->output("spectrum").set(spectrum);
  mfcc->input("spectrum").set(spectrum);

  mfcc->output("bands").set(mfccBands);
  mfcc->output("mfcc").set(mfccCoeffs);

  /////////// STARTING THE ALGORITHMS //////////////////
  cout << "-------- start processing " << audioFilename << " --------" << endl;

  audio->compute();

  cout << "audio buffer size " << audioBuffer.size() <<endl;

  cout << "frame szie " << frame.size() <<endl;

 // temp_vector.reserve(FRAME_COUNT*FEATURE_DIM); 
 // temp_vector.resize(FRAME_COUNT*FEATURE_DIM);

    // fc    = factory->create("FrameCutter",
      //                              "frameSize", frameSize,
        //                            "hopSize", hopSize);



    //FrameMap.reserve(20000);
#endif


}

FPAnalaysis::~FPAnalaysis() {

  delete audio;
  delete fc;
  delete w;
  delete spec;
  delete mfcc;
  //delete aggr;
  delete Ymloutput;

  essentia::shutdown();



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
        int total_frame ;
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


void FPAnalaysis::readmapfile(void) {

        int key;
        float value;
        cout <<"reading from file \n" << endl;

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
                cout <<"reading from file started" << endl;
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
		cout <<"no of frames are " <<frames <<endl;
                std::stringstream  ss3(node);
                //int key;
                ss3>>key;
                FrameMap[key] = frames;
                ++resizeF;
		std::cout << "key in data base  is " << key <<std::endl;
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
	
       				cout <<"row " << row_index << "  col index " << col_index << " value " << weight1 << endl;

                 	        //*dataPtr = weight1;
				//cout <<"valuoe----" << weight1 << endl;
                                //++dataPtr;
			}
			++col_index;

			if (col_index % FEATURE_DIM==0) {
                            //cout <<"new row in one map  " << row_index <<"   " << col_index <<"  "<<endl;
                            col_index = 0;
			    feature2DVec_search.push_back(feature_search);
			    ++row_index;
			}
			//  cout<<"w:   " << weight1 << " .at " <<p2 <<",";
			// temp_vector.at(p2) = weight1;
			++p2;

		}	

                 row_index = 0;
                 
       #endif

                UpmapFeature[key] = feature2DVec_search; 
		//++iter_search; // move to next map of file.
	}
#endif
 
}



#if 1 

int FPAnalaysis::readnext10(void) {

  int index = 0;
  while (index < 10) {

       //2. // read 10 frames of cuurent segment
        fc->compute();
        if (!frame.size() && index > 10) {
            break;
         }
        // if the frame is silent, just drop it and go on processing
        if (isSilent(frame)) continue;
	w->compute();
	spec->compute();
	mfcc->compute();

	feature2DVec.push_back(mfccCoeffs);
        pool.add("lowlevel.mfcc", mfccCoeffs);
        mapFeature.insert(std::make_pair(0, feature2DVec ) );

	++index;
   }

  
   return index; 
}




// compare 10 frames of currnet database map with read maps. 
int FPAnalaysis::compareMapFrames(int frameCnt, auto vector2d ) {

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
	int curMapSize = currentMap.size();
	int SrMapSize = searchMap.size(); 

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
	cout <<"now seraching-----";

#if 1 
	//displayMap(searchMap);

	for(auto ii=currentMap.begin(); ii!=currentMap.end(); ++ii){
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
				//std::cout <<"data of cuurent file:   "  << datavector[i][j] << "  ";

			}
			++curFrameCount;
			std::cout << std::endl;
		}


#endif

	}

#endif

#if 1
	i = frameCnt;
	// ONLY 10 FRAMES
	while( index < 10/* vector2d.size()*/) {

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


	thresh1 = (frame_count/curFrameCount)*100;

	cout <<"frame count  " << frame_count <<"current frame count  " << curFrameCount << "search_iter->first  " << search_iter->first << endl;
	if (thresh1 > 90) {

		status = true;
		break;
	}

#endif

#endif

  return status;
}



// for every 10 frame segment, check the matches in all maps of database.
// means 10 frame segment is serached in databae map .
void FPAnalaysis::computeSegment() {

   // 10 is configurable......
   //0 while ( there are still segments) {
   int compareCount = 0;

   MapFeatureT::iteration databaseMapItr;
   databaseMapItr = = mapFeature.begin(); 

   // iterate the data base map  , for each 10 frame map of input segment.    
   while ( databaseMapItr != mapFeature.end()) {
       key = databaseMapItr->first;
       framecount = frameMap[key];  
       i = map_count*framecount;
       cout <<"row index" << i <<" vector size" << vector2d.size() << endl;
       row1 = 0;
       frame_count = 0; 

       // for every map in data base, compare the map of 10 frame of currnet segment.
       // if recheck matches, then serach ends and return the key
       while ( true)  {

	    // get map of 10 currnet segment frames and and create map of 10 frames
	    readnext10();
	    status = compareMapFrames(i, databaseMapItr->second); // if matches then try to read next 10 frames
	    
	    if (status == True && compareCount < 2) {
	       ++compareCount;
	       continue;  

	     }

	    // i is offset with respect initial postion of two 2d, from that we need to process next 10, it is exyepec
	    // that i + 10, is processed in compareMapFrames.
	     status = recheckframeMatches((i + 10), databaseMapItr->second);

	       //status is key  
	       if (status > 0) {

		       // key = status;
		       break;
		       // now this map cout or key is fine.

	       }

       }

	   if ( rechk is true berak map iteration) {
		   break;// this will come out of map count;

	   }

	   // expect that this reset the buffers and file.
           audio->compute();
	   // get the next map from database
	   //infile.seekg ( 0, ios::beg);
	   // reset the input segment file
	   // file.seek_begin(ts_segmentfile);
	   ++databaseMapItr; 
           ++map_count;
           ++databaseMapItr;

   }

   compareCount = 0;
   // serach is success then check for violataion) 
   while (key and readnext10()!= end ) {

	   // read next 10 frames 
	   status = compareMapFrames(); // if matches then try to read next 10 frames
	   if(true) {
            ++compareCount;

	   }else {

		break;   
	   }


   }
  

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



}



          
//, adavnace probiing---->next 10 frame from cuurnet segment and next 10 frames of cuurnet maps
//offset frame is , in 2d, where to start from, that at what offset of 2d , serach will begin.
FPAnalaysis::recheckframeMatches(int offsetFrame, auto vector2d) {

	//then , this map is good macth and try read next 10 frames of segment and match with next 10 frame of currnet maps,
	// if macth is gaian found then this is perfect macth and do further?? 
	// if 3 or 4 shot of consecutive 10 frames, matches then this 100% match found.
	int compareCount = 0;
	int index = 0;
	int increment_frames = 10;
	while (readnext10() != end) {
	  // 
          status = compareframeMaps((offsetFrame + increment_frames), vector2d);
	   if (status == true) {
              ++compareCount;
	   }

	   if (compareCount > 10) {

		   break;
	   }


#if 0
	   // file do no have more then this maps
	   if (index > 2000) {

		   break;
	   }

#endif

	   ++index;
	   increment_frames += 10;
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



#endif


void FPAnalaysis::display(auto &v) {

   for (auto i = v.begin(); i != v.end(); ++i)
         std::cout << *i << ' ';

}





void FPAnalaysis::displayMap(auto &mapFeature) {


  unsigned j= 0;
  unsigned k = 0;
  cout << "displaying feature vector \n" <<endl;
  for(auto ii=mapFeature.begin(); ii!=mapFeature.end(); ++ii){
	  cout <<"key is ----" << (*ii).first << "-------------------------: ";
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

  cout <<"fonsoihed display" <<endl;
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


