#define Ana_2chambers_cxx
#include "Ana_2chambers.h"
#include <TH2.h>
#include <TStyle.h>
#include <TCanvas.h>
#include <vector>
#include <algorithm>

// Function to save cluster width data points to a txt file
void SaveToTextFile(const char* filename, TH1F* histogram) {
    if (!histogram) {
        std::cerr << "Error: Null pointer to histogram!" << std::endl;
        return;
    }
int numBins = histogram->GetNbinsX();
    double xValue, yValue;

    std::ofstream outfile(filename);
    if (outfile.is_open()) {
        for (int bin = 1; bin <= numBins; bin++) {
            //xValue = histogram->GetBinCenter(bin);
            yValue = histogram->GetBinContent(bin);
            outfile /*<< xValue << "\t" */ << yValue << std::endl;
        }
        outfile.close();
        std::cout << "Data points saved to " << filename << std::endl;
    } else {
        std::cerr << "Error: Unable to open file " << filename << std::endl;
    }
}

void SaveEachEvent(const char* filename, int eventID, double clusterpositionT1, double clusterpositionT2) {
    std::ofstream outfile;
    outfile.open(filename, std::ios_base::app);  // Open file in append mode

    if (outfile.is_open()) {
        // Write the event ID and both chamber positions to the file
        outfile << eventID << "\t" << clusterpositionT1 << "\t" << clusterpositionT2 << std::endl;
        outfile.close();
    } else {
        std::cerr << "Error: Unable to open file " << filename << std::endl;
    }
}


void SaveTGraphToTextFile(const char* filename, TGraph* graph) {
    if (!graph) {
        std::cerr << "Error: Null pointer to TGraph!" << std::endl;
        return;
    }

    int numPoints = graph->GetN();
    double xValue, yValue;

    std::ofstream outfile(filename);
    if (outfile.is_open()) {
    
        for (int point = 0; point < numPoints; point++) {
            graph->GetPoint(point, xValue, yValue);
            if (xValue != 0.0 || yValue != 0.0) {
                outfile << xValue << "\t" << yValue << std::endl;
            }
            
        }
        outfile.close();
        std::cout << "Data points from TGraph saved to " << filename << std::endl;
    } else {
        std::cerr << "Error: Unable to open file " << filename << std::endl;
    }
}
    

void Ana_2chambers::Loop()
{
//   In a ROOT session, you can do:
//      root> .L Ana_2chambers.C
//      root> Ana_2chambers t
//      root> t.GetEntry(12); // Fill t data members with entry number 12
//      root> t.Show();       // Show values of entry 12
//      root> t.Show(16);     // Read and show values of entry 16
//      root> t.Loop();       // Loop on all entries
//

//     This is the loop skeleton where:
//    jentry is the global entry number in the chain
//    ientry is the entry number in the current Tree
//  Note that the argument to GetEntry must be:
//    jentry for TChain::GetEntry
//    ientry for TTree::GetEntry and TBranch::GetEntry
//
//       To read only selected branches, Insert statements like:
// METHOD1:
//    fChain->SetBranchStatus("*",0);  // disable all branches
//    fChain->SetBranchStatus("branchname",1);  // activate branchname
// METHOD2: replace line
//    fChain->GetEntry(jentry);       //read all branches
//by  b_branchname->GetEntry(ientry); //read only this branch

    TH1F *h_strps_perevent_T1= new TH1F("h_strps_perevent_T1", "Strips/Event",50,0,50);
    TH1F *h_strps_perevent_T2= new TH1F("h_strps_perevent_T2", "Strips/Event",50,0,50);
    TH1F *h_strps_perevent_T3= new TH1F("h_strps_perevent_T3", ";# of strips/evnt",50,0,50);
    TH1F *h_strps_perevent_T4= new TH1F("h_strps_perevent_T4", ";# of strips/evnt",50,0,50);
  	
    TH1F *h_Tomo_1_stiprs = new TH1F ("h_Tomo_1_stiprs", "Strip number; Strip", 768, 0, 768);
    TH1F *h_Tomo_2_stiprs = new TH1F ("h_Tomo_2_stiprs", "Strip number; Strip", 768, 0, 768);
    TH1F *h_Tomo_3_stiprs = new TH1F ("h_Tomo_3_stiprs", "Strip number; Strip", 768, 0, 768);
    TH1F *h_Tomo_4_stiprs = new TH1F ("h_Tomo_4_stiprs", "Strip number; Strip", 768, 0, 768);
    
    TH1F *h_maxq_Tomo_1 = new TH1F("h_maxq_Tomo_1", "Artemis Strip Charge per Event", 2500, 0, 2500);
    TH1F *h_maxq_Tomo_2 = new TH1F("h_maxq_Tomo_2", "Daphne Strip Charge per Event", 2500, 0, 2500);
    TH1F *h_maxq_Tomo_3 = new TH1F("h_maxq_Tomo_3", "Tomo-3 Strip Charge per Event", 2500, 0, 2500);
    TH1F *h_maxq_Tomo_4 = new TH1F("h_maxq_Tomo_4", "Tomo-4 Strip Charge per Event", 2500, 0, 2500);
// Plots for APVs
TH1F* h_chip1 = new TH1F("h_chip1", "APV 1 X; Channel ", 128, 0, 128);
TH1F* h_chip2 = new TH1F("h_chip2", "APV 2 X; Channel ", 128, 0, 128);
TH1F* h_chip3 = new TH1F("h_chip3", "APV 3 X; Channel ", 128, 0, 128);
TH1F* h_chip4 = new TH1F("h_chip4", "APV 4 X; Channel ", 128, 0, 128);
TH1F* h_chip5 = new TH1F("h_chip5", "APV 5 X; Channel ", 128, 0, 128);
TH1F* h_chip6 = new TH1F("h_chip6", "APV 6 X; Channel ", 128, 0, 128);
TH1F* h_chip7 = new TH1F("h_chip7", "APV 1 Y; Channel ", 128, 0, 128);
TH1F* h_chip8 = new TH1F("h_chip8", "APV 2 Y; Channel ", 128, 0, 128);
TH1F* h_chip9 = new TH1F("h_chip9", "APV 3 Y; Channel ", 128, 0, 128);
TH1F* h_chip10 = new TH1F("h_chip10", "APV 4 Y; Channel ", 128, 0, 128);
TH1F* h_chip11 = new TH1F("h_chip11", "APV 5 Y; Channel ", 128, 0, 128);
TH1F* h_chip12 = new TH1F("h_chip12", "APV 6 Y; Channel ", 128, 0, 128);
TH1F* h_chip13 = new TH1F("h_chip13", "APV 1 Xb; Channel ", 128, 0, 128);
TH1F* h_chip14 = new TH1F("h_chip14", "APV 2 Xb; Channel ", 128, 0, 128);
TH1F* h_chip15 = new TH1F("h_chip15", "APV 3 Xb; Channel ", 128, 0, 128);
TH1F* h_chip16 = new TH1F("h_chip16", "APV 4 Xb; Channel ", 128, 0, 128);
TH1F* h_chip17 = new TH1F("h_chip17", "APV 5 Xb; Channel ", 128, 0, 128);
TH1F* h_chip18 = new TH1F("h_chip18", "APV 6 Xb; Channel ", 128, 0, 128);
TH1F* h_chip19 = new TH1F("h_chip19", "APV 1 Yb; Channel ", 128, 0, 128);
TH1F* h_chip20 = new TH1F("h_chip20", "APV 2 Yb; Channel ", 128, 0, 128);
TH1F* h_chip21 = new TH1F("h_chip21", "APV 3 Yb; Channel ", 128, 0, 128);
TH1F* h_chip22 = new TH1F("h_chip22", "APV 4 Yb; Channel ", 128, 0, 128);
TH1F* h_chip23 = new TH1F("h_chip23", "APV 5 Yb; Channel ", 128, 0, 128);
TH1F* h_chip24 = new TH1F("h_chip24", "APV 6 Yb; Channel ", 128, 0, 128);

//Plots for cluster width
    TH1F *h_Tomo_1_cluster_width = new TH1F("h_Tomo_1_cluster_width", "Artemis Cluster Size", 50, 0, 50);
    TH1F *h_Tomo_2_cluster_width = new TH1F("h_Tomo_2_cluster_width", "Daphne Cluster Size ", 50, 0, 50);
    TH1F *h_Tomo_3_cluster_width = new TH1F("h_Tomo_3_cluster_width", "Tomo-3 Cluster Size ", 50, 0, 50);
    TH1F *h_Tomo_4_cluster_width = new TH1F("h_Tomo_4_cluster_width", "Tomo-4 Cluster Size ", 50, 0, 50);
//Plots for clusters per event
    TH1F *h_Tomo_1_clusters_perevent = new TH1F("h_Tomo_1_clusters_perevent", "Artemis Clusters/Event", 50, 0, 50);
    TH1F *h_Tomo_2_clusters_perevent = new TH1F("h_Tomo_2_clusters_perevent", "Daphne Cluster/Event", 50, 0, 50);
    TH1F *h_Tomo_3_clusters_perevent = new TH1F("h_Tomo_3_clusters_perevent", "Tomo-3 Clusters/Event", 50, 0, 50);
    TH1F *h_Tomo_4_clusters_perevent = new TH1F("h_Tomo_4_clusters_perevent", "Tomo-4 Cluster/Event", 50, 0, 50);
//Plots for cluster maxq
    TH1F *h_Tomo_1_clusters_maxq = new TH1F("h_Tomo_1_clusters_maxq", "Artemis Cluster Charge ", 10000, 0, 10000);
    TH1F *h_Tomo_2_clusters_maxq = new TH1F("h_Tomo_2_clusters_maxq", "Daphne Cluster Charge ", 10000, 0, 10000);
    TH1F *h_Tomo_3_clusters_maxq = new TH1F("h_Tomo_3_clusters_maxq", "?-T3 Cluster Charge ", 10000, 0, 10000);
    TH1F *h_Tomo_4_clusters_maxq = new TH1F("h_Tomo_4_clusters_maxq", "?-T4 Cluster Charge ", 10000, 0, 10000);

    TH1F *h_Tomo_1_leadingcluster_q = new TH1F("h_Tomo_1_leadingcluster_q", "Artemis Leading Cluster Charge ", 10000, 0, 10000);
    TH1F *h_Tomo_2_leadingcluster_q = new TH1F("h_Tomo_2_leadingcluster_q", "Daphne Leading Cluster Charge ", 10000, 0, 10000);
    TH1F *h_Tomo_3_leadingcluster_q = new TH1F("h_Tomo_3_leadingcluster_q", "?-T3 Leading Cluster Charge ", 10000, 0, 10000);
    TH1F *h_Tomo_4_leadingcluster_q = new TH1F("h_Tomo_4_leadingcluster_q", "?-T4 Leading Cluster Charge ", 10000, 0, 10000);
        
    TH1F *h_Tomo_1_cluster_position = new TH1F ("h_Tomo_1_cluster_position", "Artemis Cluster Position; Strip", 768, 0, 768);
    TH1F *h_Tomo_2_cluster_position = new TH1F ("h_Tomo_2_cluster_position", "Daphne Cluster Position; Strip", 768, 0, 768);
    TH1F *h_Tomo_3_cluster_position = new TH1F ("h_Tomo_3_cluster_position", "Tomo 3 Cluster Position; Strip", 768, 0, 768);
    TH1F *h_Tomo_4_cluster_position = new TH1F ("h_Tomo_4_cluster_position", "Tomo 4 Cluster Position; Strip", 768, 0, 768);
//PLots for strip region charge
TH1F *h_Tomo_1_region_q = new TH1F("h_Tomo_1_region_q", "Artemis-T1 Region Charge ", 2500, 0, 2500);
TH1F *h_Tomo_2_region_q = new TH1F("h_Tomo_2_region_q", "Daphne-T2 Region Charge ", 2500, 0, 2500);
TH1F *h_Tomo_3_region_q = new TH1F("h_Tomo_3_region_q", "?-T3 Region Charge ", 2500, 0, 2500);
TH1F *h_Tomo_4_region_q = new TH1F("h_Tomo_4_region_q", "?-T4 Region Charge ", 2500, 0, 2500);
    
//graph for cluster position
    
TH1F *positiongraph1 = new TH1F ("charge_centroid_T1", "Artemis Charge Centroid; Strip", 768, 0, 768);
TH1F *positiongraph2 = new TH1F ("charge_centroid_T2", "Daphne Cluster Position; Strip", 768, 0, 768);    
 
TH1F *h_Tomo_1_leading_position = new TH1F ("h_Tomo_1_leading_position", "Artemis Leading Cluster Position; Strip", 768, 0, 768);
TH1F *h_Tomo_2_leading_position = new TH1F ("h_Tomo_2_leading_position", "Daphne Leading Cluster Position; Strip", 768, 0, 768); 

    
//TGraph *positiongraph1 = new TGraph(8);
//positiongraph1->SetMarkerStyle(20); // Set marker style
//TGraph *positiongraph2 = new TGraph(8);
//positiongraph2->SetMarkerStyle(20); // Set marker style

TH1F *missinggT1 = new TH1F ("missing strips T1", "Artemis Missing Strips vs Cluster Size; Size (Strip)", 50, 0, 50);
TH1F *missinggT2 = new TH1F ("missing strips T2", "Daphne Missing Strips vs Cluster Size; Size (Strip)", 50, 0, 50);  

//TGraph *missinggT1 = new TGraph(8);
//missinggT1->SetMarkerStyle(20); // Set marker style
//TGraph *missinggT2 = new TGraph(8);
//missinggT2->SetMarkerStyle(20); // Set marker style
    
      //  79969,99939 (noise) ,99458 , 99453
    int nstpT1=0, nstpT2=0, nstpT3=0, nstpT4=0;

    if (fChain == 0) return;
   Long64_t nentries = fChain->GetEntriesFast(); //retrieve numbers of entries(events) and assign to nentries;

   Long64_t nbytes = 0, nb = 0;
      //for (Long64_t jentry=46204 44218; jentry<nentries;jentry++) 54831 {
   for (Long64_t jentry=0; jentry<nentries;jentry++) {
      Long64_t ientry = LoadTree(jentry);
      if (ientry < 0) break;
      nb = fChain->GetEntry(jentry);   nbytes += nb; //number of entries in ttree;
      // if (Cut(ientry) < 0) continue;

  //   My CODE    *******************HOW STRIPS AND Q VALUES ARE SORTED******************************************************************************************
        int index =0; //for tomo3
        int index4 =0; //for tomo4
        int nstrips  = mmStrip->size();
         std::vector<int> sortedStripsT1(nstrips);	std::vector<int> sortedQT1(nstrips); 
         std::vector<int> sortedStripsT2(nstrips);	std::vector<int> sortedQT2(nstrips); 
         std::vector<int> sortedStripsT3(nstrips);      std::vector<int> sortedQT3(nstrips); 
         std::vector<int> sortedStripsT4(nstrips);      std::vector<int> sortedQT4(nstrips);
        //cluster variables**********************
        int clusterWidthT1 = 1;		int clusterWidthT2 = 1;		int clusterWidthT3 = 1;		int clusterWidthT4 = 1;
	int numclustersT1 = 0;		int numclustersT2 = 0;		int numclustersT3 = 0;		int numclustersT4 = 0;
	int sumClusterQT1 = 0;		int sumClusterQT2 = 0;		int sumClusterQT3 = 0;		int sumClusterQT4 = 0;
	
	int current_cluster_QT1 = 0;	int current_cluster_QT2 = 0; 	int current_cluster_QT3 = 0; 	int current_cluster_QT4 = 0;
	int max_cluster_QT1 = 0;	int max_cluster_QT2 = 0; 	int max_cluster_QT3 = 0; 	int max_cluster_QT4 = 0;
	
	double clusterWeightT1 = 0; 	double clusterpositionT1 = 0; 	double clusterWeightT3 = 0; 	double clusterpositionT3 = 0;
	double clusterWeightT2 = 0; 	double clusterpositionT2 = 0; 	double clusterWeightT4 = 0; 	double clusterpositionT4 = 0;		
					double leading_clusterpositionT1=0;
					double leading_clusterpositionT2=0;
	
	int missingstripT1 =0;
	int missingstripT2 =0;

     std::vector<int> missingT1;         std::vector<int> missingT2;
     
     std::vector<int> sizeT1;		 std::vector<int> sizeT2;


// store strip and  charge values for each tomo
std::vector<std::pair<int, int>> stripsWithQT1(nstrips); std::vector<std::pair<int, int>> stripsWithQT2(nstrips); 
std::vector<std::pair<int, int>> stripsWithQT3(nstrips); std::vector<std::pair<int, int>> stripsWithQT4(nstrips);

// Index variables for each tomo
int indexT1 = 0; int indexT2 = 0; int indexT3 = 0; int indexT4 = 0;

// Populate the vectors
for (int i = 0; i < nstrips; i++) {
    if (mmChamber->at(i) == "Tomo-1") {
        stripsWithQT1[indexT1] = std::make_pair(mmStrip->at(i), max_q->at(i));
        indexT1++;
    }}
    for (int i = 0; i < nstrips; i++) {
    if (mmChamber->at(i) == "Tomo-2") {
        stripsWithQT2[indexT2] = std::make_pair(mmStrip->at(i), max_q->at(i));
        indexT2++;
    }
}
for (int i = 0; i < nstrips; i++) {

    if (mmChamber->at(i) == "Tomo-3") {
        stripsWithQT2[indexT3] = std::make_pair(mmStrip->at(i), max_q->at(i));
        indexT3++;
    }
}
for (int i = 0; i < nstrips; i++) {

    if (mmChamber->at(i) == "Tomo-4") {
        stripsWithQT2[indexT4] = std::make_pair(mmStrip->at(i), max_q->at(i));
        indexT4++;
    }
}
// Resize the vectors to remove the unused elements
stripsWithQT1.resize(indexT1); stripsWithQT2.resize(indexT2); stripsWithQT3.resize(indexT3); stripsWithQT4.resize(indexT4);

// Sort the vectors based on strip values ascending
std::sort(stripsWithQT1.begin(), stripsWithQT1.end(),
    [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
        return a.first < b.first;
    }
);

std::sort(stripsWithQT2.begin(), stripsWithQT2.end(),
    [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
        return a.first < b.first;
    }
);
std::sort(stripsWithQT3.begin(), stripsWithQT3.end(),[](const std::pair<int, int>& a, const std::pair<int, int>& b) {
        return a.first < b.first;
    }
);
std::sort(stripsWithQT4.begin(), stripsWithQT4.end(),
    [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
        return a.first < b.first;
    }
);
// Extract sorted strips and Q values into separate arrays for each tomography ,,,  den to xrhsimopoieis kapou xanetai whys
for (int i = 0; i < stripsWithQT1.size(); i++) {
    sortedStripsT1[i] = stripsWithQT1[i].first;
    sortedQT1[i] = stripsWithQT1[i].second;
}

for (int i = 0; i < stripsWithQT2.size(); i++) {
    sortedStripsT2[i] = stripsWithQT2[i].first;
    sortedQT2[i] = stripsWithQT2[i].second;
}
for (int i = 0; i < stripsWithQT3.size(); i++) {
    sortedStripsT3[i] = stripsWithQT3[i].first;
    sortedQT3[i] = stripsWithQT3[i].second;
}
for (int i = 0; i < stripsWithQT4.size(); i++) {
    sortedStripsT4[i] = stripsWithQT4[i].first;
    sortedQT4[i] = stripsWithQT4[i].second;
}
       
       
//*******************************************************************SORTING COMPLETED****************************************************************************

  	       //  cout << "size: " << nstrips << endl;
//********************************************************************** K LOOP **********************************************************************************

//cout << "indexT1 " << indexT1 << " index T2 " << indexT2 << "Events " <<jentry << endl;
       for(int k=0; k<nstrips; k++)
       {
            index = k - indexT1 -indexT2;
            index4 = k - indexT1 - indexT2 - indexT3;
            
    
            
            //*******************************************************TOMO 1*****************************TOMO 1**************************
	    
								if (mmChamber->at(k) =="Tomo-1" )	
														
															
  	           { 
  	           

  	  
  	    //    cout <<mmChamber->at(k) << "k: " << k << "\t" << "mmStrip: " << mmStrip->at(k) << "\t" << "sorted: " << stripsWithQT1[k].first << "\t" << "maxq: " << max_q->at(k) << "\t" << "sorted: " << stripsWithQT1[k].second << "\t" << "Event: " << jentry << "\t"<< "clusterWidthT1 " <<clusterWidthT1 << "\t" << "clusterQ" << sumClusterQT1  /* << "\t" << "LeadingQ" << current_cluster_QT1 */ << "\t" << endl; //"Position" << clusterpositionT1 << endl;
   		
if (mmStrip->at(k) >= 0 and mmStrip->at(k) <= 767){ //choose the strip region (0  767)!	
h_Tomo_1_stiprs->Fill(mmStrip->at(k)); //RAW
h_maxq_Tomo_1->Fill(max_q->at(k));}     //RAW

                
if (stripsWithQT1[k].first >= 0 and stripsWithQT1[k].first <= 767){ //choose the strip region for CLUSTERING (0  767)!

if(stripsWithQT1[k].second >0){
h_Tomo_1_region_q->Fill(stripsWithQT1[k].second);} //dialexe mia perioxh apo panw gia na deis to fortio twn strips

    if (stripsWithQT1[k + 1].first - stripsWithQT1[k].first == 1) { // Strips are consecutive
    
     clusterWidthT1++;
     sumClusterQT1 += stripsWithQT1[k].second;
     clusterWeightT1 += stripsWithQT1[k].first*stripsWithQT1[k].second;
      positiongraph1->Fill(stripsWithQT1[k].first, stripsWithQT1[k].second);


 //   positiongraph1->SetPoint(k, stripsWithQT1[k].first, stripsWithQT1[k].second);
    
} else if (stripsWithQT1[k + 1].first - stripsWithQT1[k].first == 2) { // Account for the missing strip 

     clusterWidthT1 += 2; 
     sumClusterQT1 += stripsWithQT1[k].second; 
     clusterWeightT1 += stripsWithQT1[k].first*stripsWithQT1[k].second;
     missingstripT1 ++;
  //   positiongraph1->SetPoint(k, stripsWithQT1[k].first, stripsWithQT1[k].second);
    positiongraph1->Fill(stripsWithQT1[k].first, stripsWithQT1[k].second);
    }
    
    else {
    
    
    if (clusterWidthT1 >=2 and clusterWidthT1<9){ //cut for cluster width
    //  missingT1.push_back(missingstripT1);
      sumClusterQT1 += stripsWithQT1[k].second;
      //  	  positiongraph1->Fill(clusterpositionT1, sumClusterQT1);
      if (clusterWidthT1 ==8){
     // missinggT1->SetPoint(k, clusterWidthT1, missingstripT1);
     missinggT1->Fill(missingstripT1); 
         positiongraph1->Fill(stripsWithQT1[k].first, stripsWithQT1[k].second);
      }
           
      
    if (sumClusterQT1 >= 100){ // and sumClusterQT1 < 0){ //cut for cluster charge
      numclustersT1++;
      clusterWeightT1 += stripsWithQT1[k].first*stripsWithQT1[k].second;
      clusterpositionT1 = clusterWeightT1/sumClusterQT1;
h_Tomo_1_clusters_maxq->Fill(sumClusterQT1);
h_Tomo_1_cluster_width->Fill(clusterWidthT1);
      current_cluster_QT1 = sumClusterQT1;
h_Tomo_1_cluster_position->Fill(clusterpositionT1);
         sizeT1.push_back(clusterWidthT1);

//positiongraph1->SetPoint(k, stripsWithQT1[k].first, stripsWithQT1[k].second);
 // positiongraph1->Fill(stripsWithQT1[k].first, stripsWithQT1[k].second); gia fortio olwn twn strips of cluster
  
  

  	  
  	  

//                               cout << "T1 Cluster Position " << clusterpositionT1 << " " << "charge" << sumClusterQT1 << endl;
}}
    if (current_cluster_QT1 > max_cluster_QT1) {
	max_cluster_QT1 = current_cluster_QT1; 
	leading_clusterpositionT1 = clusterpositionT1;
	h_Tomo_1_leading_position->Fill(leading_clusterpositionT1);
	}
	//	cout << "Tomo-1k: " << "\t" << jentry << "\t" << "Leading Position" << "\t" << leading_clusterpositionT1 << endl;
 	clusterWidthT1 = 1;
 	sumClusterQT1 = 0;
	clusterWeightT1 =0;
 	clusterpositionT1 = 0;
 	missingstripT1 =0;
   }
}


    int apv = srsChip->at(k);			//APV plots (mona=slave)
    int channel = srsChan->at(k);
   if (apv == 1) {
    h_chip1->Fill(channel);
} else if (apv == 0) {
    h_chip2->Fill(channel);
} else if (apv == 3) {
    h_chip3->Fill(channel);
} else if (apv == 2) {
    h_chip4->Fill(channel);
} else if (apv == 5) {
    h_chip5->Fill(channel);
} else if (apv == 4) {
    h_chip6->Fill(channel);
} 
 
               nstpT1++;
               sortedStripsT1.clear();
               stripsWithQT1.clear();
               sortedQT1.clear();

               } // end of TOMO-1
            
            //**********************************************************TOMO 2 ********************************************
            
         							if (mmChamber->at(k) =="Tomo-2" ){  								


             
             	
     //      cout << "Tomo-2k: " << k << "\t" << "mmStrip: " << mmStrip->at(k) << "\t" << "sorted: " << stripsWithQT2[k - indexT1].first << "\t" << "maxq: " << max_q->at(k) << "\t" << "sorted: " << stripsWithQT2[k - indexT1].second << "\t" << "Event: " << jentry << "\t"<< "clusterWidthT2 " <<clusterWidthT2 << "\t" << "clusterQ" << sumClusterQT2 << endl; //"\t" << "Position" << clusterpositionT2 << endl;

h_Tomo_2_stiprs->Fill(mmStrip->at(k)); //raw
h_maxq_Tomo_2->Fill(max_q->at(k));     //raw
     
             
             
            index = k - indexT1 -indexT2;
//cout << sortedStripsT2[index] << "\t" << stripsWithQT2[k-indexT1].first << endl; */   //OTAN VALEIS KAI ALLA TOMO KANTO ETSI GIA NA KRATAS TO INDEX TOU KATHE PINAKA

  
 
    
    int apv = srsChip->at(k);				//APV plots (mona=slave)
    int channel = srsChan->at(k);
   if (apv == 7) {
    h_chip7->Fill(channel);
} else if (apv == 6) {
    h_chip8->Fill(channel);
} else if (apv == 9) {
    h_chip9->Fill(channel);
} else if (apv == 8) {
    h_chip10->Fill(channel);
} else if (apv == 11) {
    h_chip11->Fill(channel);
} else if (apv == 10) {
    h_chip12->Fill(channel);
} 
             

//xontrika anixneyw mionio me max gwnia 52
if (stripsWithQT2[k-indexT1].first >= 0 and stripsWithQT2[k-indexT1].first <= 767){ //choose the strip region for clustering (0  767)!

if(stripsWithQT2[k - indexT1].second >0){
h_Tomo_2_region_q->Fill(stripsWithQT2[k - indexT1].second);}    //dialexe mia perioxh apo panw gia na deis to fortio twn strips

if (stripsWithQT2[k + 1 - indexT1].first - stripsWithQT2[k - indexT1].first == 1) {    // Strips are consecutive

    clusterWidthT2++;
    sumClusterQT2 += stripsWithQT2[k - indexT1].second;
    clusterWeightT2 += stripsWithQT2[k-indexT1].first*stripsWithQT2[k-indexT1].second;
    
        positiongraph2->Fill(stripsWithQT2[k-indexT1].first, stripsWithQT2[k-indexT1].second);
       // positiongraph2->SetPoint(k, stripsWithQT2[k - indexT1].first, stripsWithQT2[k - indexT1].second);
} else if (stripsWithQT2[k + 1 - indexT1].first - stripsWithQT2[k - indexT1].first == 2) { // Account for the strip that hasn't been hit

    clusterWidthT2 += 2; 
    sumClusterQT2 += stripsWithQT2[k - indexT1].second; 
    clusterWeightT2 += stripsWithQT2[k-indexT1].first*stripsWithQT2[k-indexT1].second;
 missingstripT2 ++;

        positiongraph2->Fill(stripsWithQT2[k-indexT1].first, stripsWithQT2[k-indexT1].second);

      // positiongraph2->SetPoint(k, stripsWithQT2[k - indexT1].first, stripsWithQT2[k - indexT1].second);
    }
    
    else {   
      
    if (clusterWidthT2 >=2 and clusterWidthT2 <9){ //cut for cluster width 
        sumClusterQT2 += stripsWithQT2[k-indexT1].second;
      if (sumClusterQT2 >= 100){ //cut for cluster charge
        numclustersT2++;
             sizeT2.push_back(clusterWidthT2);
h_Tomo_2_clusters_maxq->Fill(sumClusterQT2);
h_Tomo_2_cluster_width->Fill(clusterWidthT2);
        current_cluster_QT2 = sumClusterQT2;
        clusterWeightT2 += stripsWithQT2[k-indexT1].first*stripsWithQT2[k-indexT1].second;
        clusterpositionT2 = clusterWeightT2/sumClusterQT2;
h_Tomo_2_cluster_position->Fill(clusterpositionT2);
        positiongraph2->Fill(stripsWithQT2[k-indexT1].first, stripsWithQT2[k-indexT1].second);
	//  positiongraph2->Fill(stripsWithQT2[k-indexT1].first, stripsWithQT2[k-indexT1].second); auto einai gia ola ta strips me to fortio toys
//	  positiongraph2->Fill(clusterpositionT2, sumClusterQT2);
//missingT1.push_back(missingstripT2);

	if (clusterWidthT2 == 8){
	
	missinggT2->Fill(missingstripT2);}

      //  positiongraph2->SetPoint(k, stripsWithQT2[k - indexT1].first, stripsWithQT2[k - indexT1].second);
                         //             cout << "T2 Cluster Position " << clusterpositionT2 << endl;

     }}
     
     if (current_cluster_QT2 > max_cluster_QT2) {
	max_cluster_QT2 = current_cluster_QT2; 
		leading_clusterpositionT2 = clusterpositionT2;
		h_Tomo_2_leading_position->Fill(leading_clusterpositionT2);
	}
	//	cout << "Tomo-2k: " << "\t" << jentry << "\t" << "Leading Position" << "\t" << leading_clusterpositionT2 << endl;
	//RESET FOR NEXT CLUSTER
	clusterWidthT2 = 1;
	sumClusterQT2=0;
	clusterWeightT2 =0;
	clusterpositionT2 = 0;
	missingstripT2 =0;
  }
        nstpT2++;
        sortedStripsT2.clear();
        sortedQT2.clear();
        stripsWithQT2.clear();
            }
            } //end of TOMO-2
	    
	    
                        //****************************************************TOMO 3***********************TOMO3*********************TOMO 3 ******************
                        				
                        							if (mmChamber->at(k) =="Tomo-3" ){  								


             
             	
       //     cout << "Tomo-3k: " << k << "\t" << "mmStrip: " << mmStrip->at(k) << "\t" << "sorted: " << stripsWithQT3[index].first << "\t" << "maxq: " << max_q->at(k) << "\t" << "sorted: " << stripsWithQT2[index].second << "\t" << "Event: " << jentry << "\t"<< "clusterWidthT3 " <<clusterWidthT3 << "\t" << "clusterQ" << sumClusterQT3 << "\t" << "Position" << clusterpositionT3 << endl;

h_Tomo_3_stiprs->Fill(mmStrip->at(k)); //raw
h_maxq_Tomo_3->Fill(max_q->at(k));     //raw
     
             
             
    /*        index = k - indexT1;
cout << sortedStripsT2[index] << "\t" << stripsWithQT2[k-indexT1].first << endl; */   //OTAN VALEIS KAI ALLA TOMO KANTO ETSI GIA NA KRATAS TO INDEX TOU KATHE PINAKA

  
 
    
    int apv = srsChip->at(k);				//APV plots (mona=slave)
    int channel = srsChan->at(k);
   if (apv == 1) {
    h_chip13->Fill(channel);
} else if (apv == 0) {
    h_chip14->Fill(channel);
} else if (apv == 3) {
    h_chip15->Fill(channel);
} else if (apv == 2) {
    h_chip16->Fill(channel);
} else if (apv == 5) {
    h_chip17->Fill(channel);
} else if (apv == 4) {
    h_chip18->Fill(channel);
} 
             

//xontrika anixneyw mionio me max gwnia 52
if (stripsWithQT3[index].first >= 0 and stripsWithQT3[index].first <= 767){ //choose the strip region for clustering (0  767)!

if(stripsWithQT3[index].second !=0){
h_Tomo_3_region_q->Fill(stripsWithQT3[index].second);}    //dialexe mia perioxh apo panw gia na deis to fortio twn strips

if (stripsWithQT3[index + 1].first - stripsWithQT3[index].first == 1) {    // Strips are consecutive

    clusterWidthT3++;
    sumClusterQT3 += stripsWithQT3[index].second;
    clusterWeightT3 += stripsWithQT3[index].first*stripsWithQT3[index].second;
    
} else if (stripsWithQT3[index +1].first - stripsWithQT3[index].first == 2) { // Account for the strip that hasn't been hit

    clusterWidthT3 += 2; 
    sumClusterQT3 += stripsWithQT3[index].second; 
    clusterWeightT3 += stripsWithQT3[index].first*stripsWithQT3[index].second;
  
    }
    
    else {   
      
    if (clusterWidthT3 >=2 and clusterWidthT3 <9 and sumClusterQT3>=50){ //cut gia megethos cluster 
        numclustersT3++;
   	sumClusterQT3 += stripsWithQT3[index].second;
h_Tomo_3_clusters_maxq->Fill(sumClusterQT3);
h_Tomo_3_cluster_width->Fill(clusterWidthT3);
        current_cluster_QT3 = sumClusterQT3;
        clusterWeightT3 += stripsWithQT3[index].first*stripsWithQT3[index].second;
        clusterpositionT3 = clusterWeightT3/sumClusterQT3;
h_Tomo_3_cluster_position->Fill(clusterpositionT3);
     }
     
     if (current_cluster_QT3 > max_cluster_QT3) {
	max_cluster_QT3 = current_cluster_QT3; 
	}
	//RESET FOR NEXT CLUSTER
	clusterWidthT3 = 1;
	sumClusterQT3=0;
	clusterWeightT3 =0;
	clusterpositionT3 = 0;
  }
        nstpT3++;
        sortedStripsT3.clear();
        sortedQT3.clear();
        stripsWithQT3.clear();
            }
            } //end of TOMO-3
                                  //****************************************************TOMO 4***********************TOMO4*********************TOMO 4 ******************
                        				
                        							if (mmChamber->at(k) =="Tomo-4" ){  								


             
             	
       //     cout << "Tomo-4k: " << k << "\t" << "mmStrip: " << mmStrip->at(k) << "\t" << "sorted: " << stripsWithQT4[index4].first << "\t" << "maxq: " << max_q->at(k) << "\t" << "sorted: " << stripsWithQT3[index4].second << "\t" << "Event: " << jentry << "\t"<< "clusterWidthT4 " <<clusterWidthT4 << "\t" << "clusterQ" << sumClusterQT4 << "\t" << "Position" << clusterpositionT4 << endl;

h_Tomo_4_stiprs->Fill(mmStrip->at(k)); //raw
h_maxq_Tomo_4->Fill(max_q->at(k));     //raw
     
             
             
    /*        index = k - indexT1;
cout << sortedStripsT2[index] << "\t" << stripsWithQT2[k-indexT1].first << endl; */   //OTAN VALEIS KAI ALLA TOMO KANTO ETSI GIA NA KRATAS TO INDEX TOU KATHE PINAKA

  
 
    
    int apv = srsChip->at(k);				//APV plots (mona=slave)
    int channel = srsChan->at(k);
   if (apv == 7) {
    h_chip19->Fill(channel);
} else if (apv == 6) {
    h_chip20->Fill(channel);
} else if (apv == 8) {
    h_chip21->Fill(channel);
} else if (apv == 9) {
    h_chip22->Fill(channel);
} else if (apv == 10) {
    h_chip23->Fill(channel);
} else if (apv == 11) {
    h_chip24->Fill(channel);
} 
             

//xontrika anixneyw mionio me max gwnia 52
if (stripsWithQT4[index4].first >= 0 and stripsWithQT4[index4].first <= 767){ //choose the strip region for clustering (0  767)!

if(stripsWithQT4[index4].second !=0){
h_Tomo_4_region_q->Fill(stripsWithQT4[index4].second);}    //dialexe mia perioxh apo panw gia na deis to fortio twn strips

if (stripsWithQT4[index4 + 1].first - stripsWithQT4[index4].first == 1) {    // Strips are consecutive

    clusterWidthT4++;
    sumClusterQT4 += stripsWithQT4[index4].second;
    clusterWeightT4 += stripsWithQT4[index4].first*stripsWithQT4[index4].second;
    
} else if (stripsWithQT4[index4 +1].first - stripsWithQT4[index4].first == 2) { // Account for the strip that hasn't been hit

    clusterWidthT4 += 2; 
    sumClusterQT4 += stripsWithQT4[index4].second; 
    clusterWeightT4 += stripsWithQT4[index4].first*stripsWithQT4[index4].second;
  
    }
    
    else {   
      
    if (clusterWidthT4 >=2 and clusterWidthT4 <9 and sumClusterQT4>=50){ //cut gia megethos cluster 
        numclustersT4++;
   	sumClusterQT4 += stripsWithQT4[index4].second;
h_Tomo_4_clusters_maxq->Fill(sumClusterQT4);
h_Tomo_4_cluster_width->Fill(clusterWidthT4);
        current_cluster_QT4 = sumClusterQT4;
        clusterWeightT4 += stripsWithQT4[index4].first*stripsWithQT4[index4].second;
        clusterpositionT4 = clusterWeightT4/sumClusterQT4;
h_Tomo_4_cluster_position->Fill(clusterpositionT4);

     }
     
     if (current_cluster_QT4 > max_cluster_QT4) {
	max_cluster_QT4 = current_cluster_QT4; 
	}
	//RESET FOR NEXT CLUSTER
	clusterWidthT4 = 1;
	sumClusterQT4=0;
	clusterWeightT4 =0;
	clusterpositionT4 = 0;
  }
        nstpT4++;
        sortedStripsT4.clear();
        sortedQT4.clear();
        stripsWithQT4.clear();
            }
            } //end of TOMO-4
      
       //cout << "clusterwidthT1 " << clusterWidthT1 << endl;
if (k==nstrips -1){

if (clusterWidthT1>1 and clusterWidthT1<9 and clusterpositionT1>0){// and (sumClusterQT1/clusterWidthT1)>=100){
	numclustersT1++;
h_Tomo_1_clusters_maxq->Fill(sumClusterQT1);
h_Tomo_1_cluster_width->Fill(clusterWidthT1);
h_Tomo_1_cluster_position->Fill(clusterpositionT1);
       // positiongraph1->SetPoint(k, stripsWithQT1[k].first, stripsWithQT1[k].second);
           //    positiongraph1->Fill(stripsWithQT1[k].first, stripsWithQT1[k].second);
           //    positiongraph1->Fill(clusterpositionT1, sumClusterQT1);
}

if (current_cluster_QT1 > max_cluster_QT1 ) { 
    	max_cluster_QT1 = current_cluster_QT1;
    }

if (clusterWidthT2>1 and clusterWidthT2<9 and clusterpositionT2>0){ //and (sumClusterQT2/clusterWidthT2)>=100){
	numclustersT2++;
 h_Tomo_2_clusters_maxq->Fill(sumClusterQT2);
 h_Tomo_2_cluster_width->Fill(clusterWidthT2);
 h_Tomo_2_cluster_position->Fill(clusterpositionT2);
        //positiongraph2->SetPoint(k, stripsWithQT2[k - indexT1].first, stripsWithQT2[k - indexT1].second);
             //   positiongraph2->Fill(stripsWithQT2[k-indexT1].first, stripsWithQT2[k-indexT1].second); allo auto
           //  	  positiongraph2->Fill(clusterpositionT2, sumClusterQT2);
             
}

if (current_cluster_QT2 > max_cluster_QT2) {
	max_cluster_QT2 = current_cluster_QT2; 
	}
if (clusterWidthT3>1 and clusterWidthT3<9 and clusterpositionT3>0){// and (sumClusterQT1/clusterWidthT1)>=100){
	numclustersT3++;
h_Tomo_3_clusters_maxq->Fill(sumClusterQT3);
h_Tomo_3_cluster_width->Fill(clusterWidthT3);
h_Tomo_3_cluster_position->Fill(clusterpositionT3);
}

if (current_cluster_QT3 > max_cluster_QT3 ) { 
    	max_cluster_QT3 = current_cluster_QT3;
    }
if (clusterWidthT4>1 and clusterWidthT4<9 and clusterpositionT4>0){// and (sumClusterQT1/clusterWidthT1)>=100){
	numclustersT4++;
h_Tomo_4_clusters_maxq->Fill(sumClusterQT4);
h_Tomo_4_cluster_width->Fill(clusterWidthT4);
h_Tomo_4_cluster_position->Fill(clusterpositionT4);
}

if (current_cluster_QT4 > max_cluster_QT4 ) { 
    	max_cluster_QT4 = current_cluster_QT4;
    }	
	}

} //end of for-loop

if (numclustersT1 !=0 and max_cluster_QT1 !=0){
 h_Tomo_1_clusters_perevent->Fill(numclustersT1);
 h_Tomo_1_leadingcluster_q->Fill(max_cluster_QT1);}
 
if (numclustersT2 !=0 and max_cluster_QT2 !=0){
h_Tomo_2_clusters_perevent->Fill(numclustersT2);
h_Tomo_2_leadingcluster_q->Fill(max_cluster_QT2);}
  
if (numclustersT3 !=0 and max_cluster_QT3 !=0){
h_Tomo_3_clusters_perevent->Fill(numclustersT3);
h_Tomo_3_leadingcluster_q->Fill(max_cluster_QT3);}

if (numclustersT4 !=0 and max_cluster_QT4 !=0){
h_Tomo_4_clusters_perevent->Fill(numclustersT4);
h_Tomo_4_leadingcluster_q->Fill(max_cluster_QT4);}

       if (nstpT1 !=0) {
       h_strps_perevent_T1-> Fill(nstpT1);
       }				
       if (nstpT2 !=0) {
       h_strps_perevent_T2-> Fill(nstpT2);
       }
       if (nstpT3 !=0) {
       h_strps_perevent_T3-> Fill(nstpT3);
       }
       if (nstpT4 !=0) {
       h_strps_perevent_T4-> Fill(nstpT4);
       }
       nstpT1=0; nstpT2=0; nstpT3=0; nstpT4=0;

      // if(jentry%100 ==0) cout<< jentry<< endl;
 
//cout << "numclustersT1 " << numclustersT1 << endl;
//cout <<" numclustersT2 " << numclustersT2 <<endl;

if  ( leading_clusterpositionT1 >0 and leading_clusterpositionT2 >0){
      SaveEachEvent("leading_cluster_position.txt", jentry, leading_clusterpositionT1, leading_clusterpositionT2);
      }
      
  }  // event Loop


  
         SaveToTextFile("cluster_width_tomo1.txt", h_Tomo_1_cluster_width);
                 SaveToTextFile("cluster_width_tomo2.txt", h_Tomo_2_cluster_width);
                  SaveToTextFile("cluster_charge_tomo1.txt", h_Tomo_1_clusters_perevent);
                SaveToTextFile("cluster_charge_tomo2.txt", h_Tomo_2_clusters_perevent);
                //  SaveToTextFile("lead_cluster_charge_tomo1.txt", h_Tomo_1_leadingcluster_q);
                 // SaveToTextFile("lead_cluster_charge_tomo2.txt", h_Tomo_2_leadingcluster_q);
SaveToTextFile("cluster_position_tomo1.txt", h_Tomo_1_cluster_position);
SaveToTextFile("cluster_position_tomo2.txt", h_Tomo_2_cluster_position);                
 //**************************************************************************************** CANVASES DRAW  **************************************               
    TCanvas *canvas = new TCanvas("canvas", "Centroid", 800, 600);
   canvas->Divide(2,1);
   canvas->cd(1); positiongraph1->Draw("HIST");           
   canvas->cd(2); positiongraph2->Draw("HIST");           
   positiongraph1->SetTitle("Artemis Charge Centroid");
   positiongraph1->GetXaxis()->SetTitle("Strip, xi");
   positiongraph1->GetYaxis()->SetTitle("Charge, qi [ADC Counts]"); 
   positiongraph2->SetTitle("Daphne Charge Centroid");    
   positiongraph2->GetXaxis()->SetTitle("Strip, xi"); 
   positiongraph2->GetYaxis()->SetTitle("Charge, qi [ADC Counts]");

     TCanvas *missing = new TCanvas("missing", "TGraph", 800, 600);
   missing->Divide(2,1);
   missing->cd(1); missinggT1->Draw("HIST");           
   missing->cd(2); missinggT2->Draw("HIST");           
   missinggT1->SetTitle("Artemis Missing Strips");
   missinggT1->GetXaxis()->SetTitle("Missing Strips");
   missinggT1->GetYaxis()->SetTitle("Entries"); 
   missinggT2->SetTitle("Daphne Missing Strips");    
   missinggT2->GetXaxis()->SetTitle("Missing Strips"); 
   missinggT2->GetYaxis()->SetTitle("Entries");
   

            
 TCanvas *c1 = new TCanvas("c1", "Strip_maps T1_T2", 100, 0, 1600, 800);
    c1->Divide(2,2);
    c1->cd(1); h_strps_perevent_T1->Draw();
    h_strps_perevent_T1->GetYaxis()->SetTitle("Entries");
    h_strps_perevent_T2->GetYaxis()->SetTitle("Entries");
    h_strps_perevent_T1->GetXaxis()->SetTitle("Number of Strips");
    h_strps_perevent_T2->GetXaxis()->SetTitle("Number of Strips");
    c1->cd(2); h_strps_perevent_T2->Draw();
    c1->cd(3); h_Tomo_1_stiprs->Draw();
    c1->cd(4); h_Tomo_2_stiprs->Draw(); 
    h_Tomo_1_stiprs->GetYaxis()->SetTitle("Entries");
    h_Tomo_2_stiprs->GetYaxis()->SetTitle("Entries");
    
/*    TCanvas *c2 = new TCanvas("c2", "Strips/event", 100, 0, 800, 800);
    c2->Divide(2,2);
    c2->cd(1); h_str_evnt_Tmm1X->Draw();
    c2->cd(2); h_str_evnt_Tmm1Y->Draw();
    c2->cd(3); h_str_evnt_Tmm2X->Draw();
    c2->cd(4); h_str_evnt_Tmm2Y->Draw();
*/
TCanvas *c3 = new TCanvas ("c3","MaxQ per Event T1_T2", 100, 0, 800, 800);
c3-> Divide(2,1);
c3->cd(1); h_maxq_Tomo_1->Draw();
c3->cd(2); h_maxq_Tomo_2->Draw();

    
TCanvas *c4 = new TCanvas  ("c4","Tomo1_APV25_maps", 100, 0, 800, 800);  
c4-> Divide(3,2);
c4->cd(1); h_chip1->Draw();
c4->cd(2); h_chip2->Draw();
c4->cd(3); h_chip3->Draw();
c4->cd(4); h_chip4->Draw();
c4->cd(5); h_chip5->Draw();
c4->cd(6); h_chip6->Draw();

TCanvas *c5 = new TCanvas  ("c5","Tomo2_APV25_maps", 100, 0, 800, 800);  
c5-> Divide(3,2);
c5->cd(1); h_chip7->Draw();
c5->cd(2); h_chip8->Draw();
c5->cd(3); h_chip9->Draw();
c5->cd(4); h_chip10->Draw();
c5->cd(5); h_chip11->Draw();
c5->cd(6); h_chip12->Draw();


TCanvas *c6 = new TCanvas("c6", "Cluster Size T1_T2", 100, 0, 1600, 800);
     c6->Divide(2,1);
       c6->cd(1); h_Tomo_1_cluster_width->Draw();
     c6->cd(2); h_Tomo_2_cluster_width->Draw();
       h_Tomo_1_cluster_width->GetXaxis()->SetTitle("Strips");
       h_Tomo_1_cluster_width->GetYaxis()->SetTitle("Entries");
    h_Tomo_2_cluster_width->GetXaxis()->SetTitle("Strips");
     h_Tomo_2_cluster_width->GetYaxis()->SetTitle("Entries");
 //      h_Tomo_1_cluster_width->GetXaxis()->CenterTitle();
 //   h_Tomo_2_cluster_width->GetXaxis()->CenterTitle();

    
TCanvas *c7 = new TCanvas("c7", "Clusters Per Event T1_T2", 100, 0, 1600, 800);
      c7->Divide(2,1);
      c7->cd(1); h_Tomo_1_clusters_perevent->Draw();
      c7->cd(2); h_Tomo_2_clusters_perevent->Draw();
      h_Tomo_1_clusters_perevent->GetXaxis()->SetTitle("Cluster Number");
        h_Tomo_1_clusters_perevent->GetYaxis()->SetTitle("Entries");
        h_Tomo_2_clusters_perevent->GetXaxis()->SetTitle("Cluster Number");
        h_Tomo_2_clusters_perevent->GetYaxis()->SetTitle("Entries");

    
    
TCanvas *c8 = new TCanvas("c8", "Cluster Charge T1_T2", 100, 0, 1600, 800);
    c8->Divide(2,1);
      c8->cd(1); h_Tomo_1_clusters_maxq->Draw();
   c8->cd(2); h_Tomo_2_clusters_maxq->Draw();
        h_Tomo_1_clusters_maxq->GetXaxis()->SetTitle("Charge [ADC counts]");
        h_Tomo_1_clusters_maxq->GetYaxis()->SetTitle("Entries");
     h_Tomo_2_clusters_maxq->GetXaxis()->SetTitle("Charge [ADC counts]");
     h_Tomo_2_clusters_maxq->GetYaxis()->SetTitle("Entries");
  
     

TCanvas *c9 = new TCanvas ("c9", "Leading Cluster Charge T1_T2", 100, 0, 1600, 800);
	c9->Divide(2,1);
	c9 -> cd(1); h_Tomo_1_leadingcluster_q->Draw();
      c9 -> cd(2); h_Tomo_2_leadingcluster_q->Draw();
      h_Tomo_1_leadingcluster_q->GetXaxis()->SetTitle("Charge [ADC counts]");
       h_Tomo_1_leadingcluster_q->GetYaxis()->SetTitle("Entries");
     h_Tomo_2_leadingcluster_q->GetXaxis()->SetTitle("Charge [ADC counts]");
     h_Tomo_2_leadingcluster_q->GetYaxis()->SetTitle("Entries");
   
/*TCanvas *c10 = new TCanvas("c10", "Cluster Size Tomo2", 100, 0, 1600, 800);
       c10->cd(1); h_Tomo_2_cluster_width->Draw();
       h_Tomo_2_cluster_width->GetXaxis()->SetTitle("Strips");
       h_Tomo_2_cluster_width->GetYaxis()->SetTitle("Entries");
       h_Tomo_2_cluster_width->GetXaxis()->CenterTitle();             
       
//TCanvas *c11 = new TCanvas("c11", "Clusters Charge Tomo2 ", 100, 0, 1600, 800);
       c11->cd(1); h_Tomo_2_clusters_maxq->Draw();
       h_Tomo_2_clusters_maxq->GetXaxis()->SetTitle("Charge [ADC counts]");
       h_Tomo_2_clusters_maxq->GetYaxis()->SetTitle("Entries");
       h_Tomo_2_clusters_maxq->GetXaxis()->CenterTitle();  */
  
     
//TCanvas *c12 = new TCanvas ("c12", "Leading Cluster Charge Tomo2", 100, 0, 1600, 800);   
   //    c12 -> cd(1); h_Tomo_2_leadingcluster_q->Draw();
  // h_Tomo_2_leadingcluster_q->GetYaxis()->SetRangeUser(0, 1000);
   
TCanvas *c13 = new TCanvas ("c13", "Cluster Position T1_T2", 100, 0, 1600, 800);
      c13-> Divide(2,1);
      c13 -> cd(1); h_Tomo_1_cluster_position->Draw();
      c13 -> cd(2); h_Tomo_2_cluster_position->Draw();
      h_Tomo_1_cluster_position->GetXaxis()->SetTitle("Strip");
      h_Tomo_1_cluster_position->GetYaxis()->SetTitle("Entries");
      h_Tomo_2_cluster_position->GetXaxis()->SetTitle("Strip");
      h_Tomo_2_cluster_position->GetYaxis()->SetTitle("Entries");
  //    h_Tomo_2_cluster_position->GetXaxis()->CenterTitle();
  //    h_Tomo_1_cluster_position->GetXaxis()->CenterTitle();
     
TCanvas *cleading = new TCanvas ("cleading", "Leading Cluster Position T1_T2", 100, 0, 1600, 800);
      cleading-> Divide(2,1);
      cleading -> cd(1); h_Tomo_1_leading_position->Draw();
      cleading -> cd(2); h_Tomo_2_leading_position->Draw();
      h_Tomo_1_leading_position->GetXaxis()->SetTitle("Strip");
      h_Tomo_1_leading_position->GetYaxis()->SetTitle("Entries");
      h_Tomo_2_leading_position->GetXaxis()->SetTitle("Strip");
      h_Tomo_2_leading_position->GetYaxis()->SetTitle("Entries");    
      
TCanvas *c14 = new TCanvas ("c14","Region Strip Charge T1_T2", 100, 0, 800, 800);
c14-> Divide(2,1);
c14->cd(1); h_Tomo_1_region_q->Draw();
c14->cd(2); h_Tomo_2_region_q->Draw(); 

//**********************************CANVASES FOR TOMO3 AND TOMO4*****************************

/*

TCanvas *c15 = new TCanvas("c15", "Strip_maps T3_T4", 100, 0, 1600, 800);
    c15->Divide(2,2);
    c15->cd(1); h_strps_perevent_T3->Draw();
    c15->cd(2); h_strps_perevent_T4->Draw();
    c15->cd(3); h_Tomo_3_stiprs->Draw();
    c15->cd(4); h_Tomo_4_stiprs->Draw(); 

TCanvas *c16 = new TCanvas ("c16","MaxQ per Event T3_T4", 100, 0, 800, 800);
c16-> Divide(2,1);
c16->cd(1); h_maxq_Tomo_3->Draw();
c16->cd(2); h_maxq_Tomo_4->Draw();

TCanvas *c17 = new TCanvas  ("c17","Tomo3_APV25_maps", 100, 0, 800, 800);  
c17-> Divide(3,2);
c17->cd(1); h_chip13->Draw();
c17->cd(2); h_chip14->Draw();
c17->cd(3); h_chip15->Draw();
c17->cd(4); h_chip16->Draw();
c17->cd(5); h_chip17->Draw();
c17->cd(6); h_chip18->Draw();

TCanvas *c18 = new TCanvas  ("c18","Tomo4_APV25_maps", 100, 0, 800, 800);  
c18-> Divide(3,2);
c18->cd(1); h_chip19->Draw();
c18->cd(2); h_chip20->Draw();
c18->cd(3); h_chip21->Draw();
c18->cd(4); h_chip22->Draw();
c18->cd(5); h_chip23->Draw();
c18->cd(6); h_chip24->Draw();


TCanvas *c19 = new TCanvas("c19", "Cluster Width T3_T4", 100, 0, 1600, 800);
    // c19->Divide(2,1);
       c19->cd(1); h_Tomo_3_cluster_width->Draw();
     //c19->cd(2); h_Tomo_4_cluster_width->Draw();
       h_Tomo_3_cluster_width->GetXaxis()->SetTitle("Strips");
       h_Tomo_3_cluster_width->GetYaxis()->SetTitle("Entries");
    // h_Tomo_4_cluster_width->GetXaxis()->SetTitle("Strips");
   //  h_Tomo_4_cluster_width->GetYaxis()->SetTitle("Entries");
       h_Tomo_3_cluster_width->GetXaxis()->CenterTitle();
  //   h_Tomo_4_cluster_width->GetXaxis()->CenterTitle();

TCanvas *c20 = new TCanvas("c20", "Clusters Per Event T3_T4", 100, 0, 1600, 800);
      c20->Divide(2,1);
      c20->cd(1); h_Tomo_3_clusters_perevent->Draw();
      c20->cd(2); h_Tomo_4_clusters_perevent->Draw();  


TCanvas *c21 = new TCanvas("c21", "Cluster Charge T3_T4", 100, 0, 1600, 800);
  //  c21->Divide(2,1);
      c21->cd(1); h_Tomo_3_clusters_maxq->Draw();
  //  c21->cd(2); h_Tomo_4_clusters_maxq->Draw();
       h_Tomo_3_cluster_width->GetXaxis()->SetTitle("Charge [ADC counts]");
       h_Tomo_3_clusters_maxq->GetYaxis()->SetTitle("Entries");
   //  h_Tomo_4_clusters_maxq->GetXaxis()->SetTitle("Charge [ADC counts]");
   //  h_Tomo_4_clusters_maxq->GetYaxis()->SetTitle("Entries");
  //   h_Tomo_4_clusters_maxq->GetXaxis()->CenterTitle();
       h_Tomo_3_clusters_maxq->GetXaxis()->CenterTitle();  

TCanvas *c24 = new TCanvas("c24", "Clusters Charge Tomo3 ", 100, 0, 1600, 800);
       c24->cd(1); h_Tomo_3_clusters_maxq->Draw();
       h_Tomo_3_clusters_maxq->GetXaxis()->SetTitle("Charge [ADC counts]");
       h_Tomo_3_clusters_maxq->GetYaxis()->SetTitle("Entries");
       h_Tomo_3_clusters_maxq->GetXaxis()->CenterTitle();
TCanvas *c25 = new TCanvas("c25", "Clusters Charge Tomo4 ", 100, 0, 1600, 800);
       c25->cd(1); h_Tomo_4_clusters_maxq->Draw();
       h_Tomo_4_clusters_maxq->GetXaxis()->SetTitle("Charge [ADC counts]");
       h_Tomo_4_clusters_maxq->GetYaxis()->SetTitle("Entries");
       h_Tomo_4_clusters_maxq->GetXaxis()->CenterTitle();            

TCanvas *c22 = new TCanvas("c22", "Cluster Width Tomo3", 100, 0, 1600, 800);
       c22->cd(1); h_Tomo_3_cluster_width->Draw();
       h_Tomo_3_cluster_width->GetXaxis()->SetTitle("Strips");
       h_Tomo_3_cluster_width->GetYaxis()->SetTitle("Entries");
       h_Tomo_3_cluster_width->GetXaxis()->CenterTitle();
TCanvas *c23 = new TCanvas("c23", "Cluster Width Tomo4", 100, 0, 1600, 800);
       c23->cd(1); h_Tomo_4_cluster_width->Draw();
       h_Tomo_4_cluster_width->GetXaxis()->SetTitle("Strips");
       h_Tomo_4_cluster_width->GetYaxis()->SetTitle("Entries");
       h_Tomo_4_cluster_width->GetXaxis()->CenterTitle();  

TCanvas *c26 = new TCanvas ("c26", "Leading Cluster Charge Tomo3", 100, 0, 1600, 800);   
       c26 -> cd(1); h_Tomo_3_leadingcluster_q->Draw();
  // h_Tomo_3_leadingcluster_q->GetYaxis()->SetRangeUser(0, 1000);
TCanvas *c27 = new TCanvas ("c27", "Leading Cluster Charge Tomo4", 100, 0, 1600, 800);   
       c27 -> cd(1); h_Tomo_4_leadingcluster_q->Draw();
  // h_Tomo_4_leadingcluster_q->GetYaxis()->SetRangeUser(0, 1000); 

TCanvas *c28 = new TCanvas ("c28", "Cluster Position T3_T4", 100, 0, 1600, 800);
      c28-> Divide(2,1);
      c28 -> cd(1); h_Tomo_3_cluster_position->Draw();
      c28 -> cd(2); h_Tomo_4_cluster_position->Draw();
      h_Tomo_3_cluster_position->GetXaxis()->SetTitle("Strip");
      h_Tomo_3_cluster_position->GetYaxis()->SetTitle("Entries");
      h_Tomo_4_cluster_position->GetXaxis()->SetTitle("Strip");
      h_Tomo_4_cluster_position->GetYaxis()->SetTitle("Entries");
      h_Tomo_4_cluster_position->GetXaxis()->CenterTitle();
      h_Tomo_3_cluster_position->GetXaxis()->CenterTitle(); 

TCanvas *c29 = new TCanvas ("c29","Region Strip Charge T3_T4", 100, 0, 800, 800);
c29-> Divide(2,1);
c29->cd(1); h_Tomo_3_region_q->Draw();
c29->cd(2); h_Tomo_4_region_q->Draw();     */
      
  cout<<  " END of analysis" << endl;
   
}
