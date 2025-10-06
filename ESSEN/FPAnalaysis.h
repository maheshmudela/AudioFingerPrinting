/*
 * edited and written by mahesh.singh@multitvsolution.com
 * Dated  2019-20
 */

#ifndef FPANALYSIS_H
#define FPANALYSIS_H
#include <essentia/pool.h>
#include "algorithmfactory.h"
#include "streamingalgorithmwrapper.h"

using namespace std;
using namespace essentia;
using namespace essentia::standard;


#define FEATURE_DIM  13
#define FRAME_COUNT  50
//#define WRITE_FILE 1000

#define READ_FILE 1001

typedef std::vector<Real> Vectors1d;
typedef std::vector<Vectors1d> Vectors2d;
typedef std::map<int, Vectors2d> MapOf2dVectors;
typedef std::vector<int,int>FrameMapT;

typedef vector<Real> FeatureV;
typedef vector<FeatureV> Feature2D;
typedef vector<int,Feature2D> Feature3D;
typedef map<int, Feature2D > MapFeatureT;
//typedef std::map<int, int> FrameMapT;


//application class.
class FPAnalaysis {

	public:
     // this will initize 
     FPAnalaysis();

     FPAnalaysis(int argc, char *argv[]);
    ~FPAnalaysis();

     //FPAnalaysis_init(int argc, char *argv);
     int Process_segment(void);
     void comparetwoMaps(void);
     //MapFeatureT const &currentMap, MapFeatureT const &searchMap);
     void readmapfile(void);
     //std::ifstream& infile, MapOf2dVectors& mapof2dvector, FeatureV &fvector, Feature2D &f2dvector);
     void display(auto &v);
     void displayMap(auto &mapFeature);








     private:
     Pool pool;
     // aggregate the results
     Pool aggrPool; // the pool with the aggregated MFCC values, 
     int sampleRate;// = 8000;
     int frameSize;// = 2048;
     int hopSize;// = 1024;
     float ms1;// = sampleRate/1000;
     float frame_ms;// = frameSize/ms1;
    float datavector[FRAME_COUNT*2][FEATURE_DIM];
    //float featureVec[FRAME_COUNT*FEATURE_DIM];
   // Vectors1d temp_vector;
    //		temp_vector.resize(FRAME_COUNT*FEATURE_DIM);
    //		float *dataPtr = temp_vector.data();

    string audioFilename;
     string outputFilename;
     string datafilename;
     Algorithm* audio ; 
     Algorithm* fc;
     Algorithm* w ;
     Algorithm* spec;
     Algorithm* mfcc;
     int FrameMap[2000]; 
     Algorithm* Ymloutput;
     MapFeatureT mapFeature, UpmapFeature, vzbc;
     Feature2D  feature2DVec; 
     Feature2D  feature2DVec_search;
     FeatureV   feature_search; 
                              
        
    // Audio -> FrameCutter
     vector<Real> audioBuffer;
  
     // FrameCutter -> Windowing -> Spectrum
     vector<Real> frame, windowedFrame;
     vector<Real> agg_feature;

     // Spectrum -> MFCC
     vector<Real> spectrum, mfccCoeffs, mfccBands;

     std::ifstream infile;



};

#endif

