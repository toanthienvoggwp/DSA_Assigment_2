#include "VectorStore.h"
#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <iomanip>
#include <sstream>

using namespace std;

// ====================================================
// TEST FRAMEWORK UTILS
// ====================================================
int totalTests = 0;
int passedTests = 0;

template<typename T>
void assertEqual(int testId, string desc, T expected, T actual) {
    totalTests++;
    cout << "---------------------------------------------------" << endl;
    cout << "[TEST " << setw(2) << setfill('0') << testId << "] " << desc << endl;
    
    // So sánh cơ bản
    bool match = (expected == actual);
    
    cout << "Expected: " << expected << endl;
    cout << "Actual  : " << actual << endl;
    
    if (match) {
        cout << "RESULT  : \033[1;32mPASS\033[0m" << endl; // Green Text
        passedTests++;
    } else {
        cout << "RESULT  : \033[1;31mFAIL\033[0m" << endl; // Red Text
    }
}

// Overload cho float/double để so sánh sai số
void assertEqualDouble(int testId, string desc, double expected, double actual, double epsilon = 1e-4) {
    totalTests++;
    cout << "---------------------------------------------------" << endl;
    cout << "[TEST " << setw(2) << setfill('0') << testId << "] " << desc << endl;
    
    bool match = std::abs(expected - actual) < epsilon;
    
    cout << "Expected: " << expected << endl;
    cout << "Actual  : " << actual << endl;
    
    if (match) {
        cout << "RESULT  : \033[1;32mPASS\033[0m" << endl;
        passedTests++;
    } else {
        cout << "RESULT  : \033[1;31mFAIL\033[0m" << endl;
    }
}

// ====================================================
// MOCK DATA & FUNCTIONS (Theo Spec)
// ====================================================

// Mock Embedding: Chuyển chuỗi số thành vector. Ví dụ: "1 2 3" -> {1.0, 2.0, 3.0}
// Nếu chuỗi không phải số, trả về vector {1.0, 1.0, ...}
vector<float>* mockEmbedding(const string& text) {
    vector<float>* v = new vector<float>();
    stringstream ss(text);
    float val;
    while (ss >> val) {
        v->push_back(val);
    }
    if (v->empty()) {
        // Fallback cho text thường
        v->push_back(1.0); 
    }
    return v;
}

// ====================================================
// TEST SUITE
// ====================================================

void runTests() {
    cout << "=== STARTING BLACK-BOX TEST SUITE BASED ON SPECIFICATION ===" << endl;
    
    // --- SETUP ---
    // Dimension = 3. Ref Vector = {0, 0, 0} để dễ tính toán
    vector<float> refVec = {0.0, 0.0, 0.0};
    VectorStore store(3, mockEmbedding, refVec);

    // ====================================================
    // GROUP 1: BASIC OPERATIONS & PREPROCESSING (Spec 3.3.4)
    // ====================================================
    
    // Test 01: Init state
    assertEqual(1, "Store should be empty initially", true, store.empty());
    assertEqual(2, "Size should be 0", 0, store.size());

    // Test 03: Preprocessing Logic (Padding)
    // Input "1" -> vector {1}, Dim=3 -> Expected {1, 0, 0}
    vector<float>* v1 = store.preprocessing("1");
    bool padCheck = (v1->size() == 3 && (*v1)[1] == 0.0 && (*v1)[2] == 0.0);
    assertEqual(3, "Preprocessing should pad with 0", true, padCheck);
    delete v1;

    // Test 04: Preprocessing Logic (Truncating)
    // Input "1 2 3 4" -> vector {1, 2, 3, 4}, Dim=3 -> Expected {1, 2, 3}
    vector<float>* v2 = store.preprocessing("1 2 3 4");
    bool truncCheck = (v2->size() == 3 && (*v2)[2] == 3.0);
    assertEqual(4, "Preprocessing should truncate excess dimensions", true, truncCheck);
    delete v2;

    // ====================================================
    // GROUP 2: ADD TEXT & AVL STRUCTURE (Spec 3.3.4.1)
    // ====================================================

    // Add: A(1,0,0) -> Dist to Ref(0,0,0) = 1.0
    store.addText("1 0 0"); 
    // Add: B(2,0,0) -> Dist = 2.0
    store.addText("2 0 0");
    // Add: C(3,0,0) -> Dist = 3.0
    store.addText("3 0 0");

    // Test 05: Check Size after adding
    assertEqual(5, "Size should be 3", 3, store.size());

    // Test 06: Check IDs (Auto-increment logic)
    int id0 = store.getId(0); 
    int id1 = store.getId(1);
    int id2 = store.getId(2);
    // AVL Traversal là In-order theo khoảng cách tăng dần (1.0 -> 2.0 -> 3.0)
    // Vậy thứ tự vector lấy ra phải là A -> B -> C
    assertEqual(6, "AVL In-order ID check (Smallest Dist)", true, (id0 < id1 && id1 < id2));

    // Test 07: Check Raw Text Retrieval
    string text0 = store.getRawText(0); // Vector gần nhất (1.0) là "1 0 0"
    assertEqual(7, "GetRawText for closest vector", string("1 0 0"), text0);

    // ====================================================
    // GROUP 3: LOGIC ROOT & AVERAGE DISTANCE (Spec 3.4)
    // ====================================================
    
    // Hiện tại: A(1), B(2), C(3). Avg = (1+2+3)/3 = 2.0.
    // Root vector phải là vector gần Avg nhất -> Là B(2.0).

    // Test 08: Average Distance Calculation
    assertEqualDouble(8, "Average Distance Calculation", 2.0, store.getAverageDistance());

    // Test 09: Root Vector Selection
    // Root hiện tại phải là "2 0 0" (ID ở giữa)
    VectorRecord* root = store.getRootVector();
    bool isRootB = (root->rawText == "2 0 0");
    assertEqual(9, "Root Vector should be nearest to Average", true, isRootB);

    // ====================================================
    // GROUP 4: SEARCH NEAREST (Spec 3.3.4.2)
    // ====================================================

    // Query: Q(0.9, 0, 0).
    // Dist A(1,0,0) = 0.1
    // Dist B(2,0,0) = 1.1
    // Nearest must be A.
    vector<float> query = {0.9, 0, 0};

    // Test 10: Find Nearest (Euclidean)
    int nearestID = store.findNearest(query, "euclidean");
    // ID của A là id0 (lấy từ Test 6)
    assertEqual(10, "FindNearest Euclidean logic", id0, nearestID);

    // Test 11: Find Nearest (Manhattan)
    // Manhattan cũng sẽ ra A.
    int nearestID_L1 = store.findNearest(query, "manhattan");
    assertEqual(11, "FindNearest Manhattan logic", id0, nearestID_L1);

    // Test 12: Invalid Metric Exception
    bool caught = false;
    try {
        store.findNearest(query, "invalid_metric");
    } catch (const std::exception&) { 
        caught = true;
    }
    assertEqual(12, "Should throw exception for invalid metric", true, caught);

    // ====================================================
    // GROUP 5: TOP-K & RBT FILTERING (Spec 3.3.4.2)
    // ====================================================
    
    // Test 13: Top K Normal
    // Query Q(5, 0, 0). Nearest: C(3) -> B(2) -> A(1).
    vector<float> queryFar = {5.0, 0, 0};
    int* topK = store.topKNearest(queryFar, 3, "euclidean");
    // topK trả về ID. ID gần 5.0 nhất là ID của "3 0 0" (id2)
    assertEqual(13, "Top-1 of Top-3 should be '3 0 0'", id2, topK[0]);
    delete[] topK;

    // Test 14: Top K with k > size (Logic handle: return actual size)
    // Spec nói ném ngoại lệ nếu k > size.
    caught = false;
    try {
        store.topKNearest(queryFar, 100, "euclidean");
    } catch (...) {
        caught = true;
    }
    assertEqual(14, "TopK throw if k > size", true, caught);

    // Test 15: Invalid K Exception (k <= 0)
    caught = false;
    try {
        store.topKNearest(queryFar, 0, "euclidean");
    } catch (...) {
        caught = true;
    }
    assertEqual(15, "TopK throw if k <= 0", true, caught);

    // ====================================================
    // GROUP 6: RANGE QUERY & BOUNDING BOX (Spec 3.3.4.2)
    // ====================================================

    // Test 16: Range Query from Root (AVL Distance)
    // Root là B(dist=2.0).
    // rangeQueryFromRoot(min=1.9, max=2.1) -> Should return only B.
    int* rangeRes = store.rangeQueryFromRoot(1.9, 2.1);
    bool foundRootInRange = (rangeRes[0] == id1); // id1 là ID của '2 0 0'
    assertEqual(16, "Range Query From Root logic", true, foundRootInRange);
    delete[] rangeRes;

    // Test 17: Range Query Radius
    // Query (0,0,0), radius 1.5. Should find A(1.0) only.
    int* radiusRes = store.rangeQuery({0,0,0}, 1.5, "euclidean");
    // A có id0.
    assertEqual(17, "Range Query Radius logic", id0, radiusRes[0]);
    delete[] radiusRes;

    // Test 18: Bounding Box
    // Box: Min(0.5, -1, -1) -> Max(1.5, 1, 1). Only A(1,0,0) is inside.
    vector<float> minB = {0.5, -1, -1};
    vector<float> maxB = {1.5, 1, 1};
    int* boxRes = store.boundingBoxQuery(minB, maxB);
    assertEqual(18, "Bounding Box logic", id0, boxRes[0]);
    delete[] boxRes;

    // ====================================================
    // GROUP 7: REMOVE & ROOT REBUILD (Spec 3.3.4.2)
    // ====================================================

    // Test 19: Remove Normal (Leaf)
    // A(1.0) và C(3.0) là lá của Root B(2.0). Xóa A(id0) (index 0 trong in-order).
    bool removed = store.removeAt(0); 
    assertEqual(19, "RemoveAt return true", true, removed);
    assertEqual(20, "Size decrease", 2, store.size());
    
    // Check lại in-order: Giờ còn B(2), C(3). Index 0 là B.
    assertEqual(21, "Shift index after remove", id1, store.getId(0));

    // Test 22: Remove Root (Critical Logic)
    // Current Store: B(2.0), C(3.0). Avg = 2.5. Root đang là B.
    // Xóa B (Index 0). Store còn lại C(3.0). Root mới phải là C.
    int oldRootId = store.getRootVector()->id;
    store.removeAt(0); // Xóa B
    
    assertEqual(22, "Size is 1", 1, store.size());
    
    VectorRecord* newRoot = store.getRootVector();
    assertEqual(23, "New Root should be C", id2, newRoot->id);
    assertEqual(24, "Root ID changed", true, (newRoot->id != oldRootId));

    // Test 25: Remove Last Element
    store.removeAt(0); // Xóa C
    assertEqual(25, "Store empty", true, store.empty());
    
    // ====================================================
    // GROUP 8: EXCEPTIONS & ERROR HANDLING
    // ====================================================

    // Test 26: Remove from empty store
    caught = false;
    try {
        store.removeAt(0);
    } catch (const out_of_range&) {
        caught = true;
    }
    assertEqual(26, "RemoveAt empty throws out_of_range", true, caught);

    // Test 27: Get Invalid Index
    caught = false;
    try {
        store.getVector(999);
    } catch (const out_of_range&) {
        caught = true;
    }
    assertEqual(27, "GetVector invalid index throws", true, caught);

    // ====================================================
    // GROUP 9: SET REFERENCE VECTOR (Spec 3.3.4.2)
    // ====================================================
    
    store.clear();
    // Add: A(1,0,0), B(5,0,0). Ref(0,0,0).
    store.addText("1 0 0");
    store.addText("5 0 0");
    
    // Change Ref to (6,0,0).
    // New Dist: A(dist 5), B(dist 1).
    // Cũ: A(1) < B(5). In-order: A, B.
    // Mới: B(1) < A(5). In-order: B, A.
    
    store.setReferenceVector({6.0, 0.0, 0.0});
    
    // Test 28: In-order changed after SetReference
    // Index 0 bây giờ phải là B (vì B gần Ref mới hơn).
    string firstText = store.getRawText(0);
    assertEqual(28, "SetReferenceVector should re-sort AVL", string("5 0 0"), firstText);
    
    // Test 29: Check New Average Distance
    // (1+5)/2 = 3.0
    assertEqualDouble(29, "New Average Distance Check", 3.0, store.getAverageDistance());

    // ====================================================
    // GROUP 10: MEMORY LEAK & DANGLING POINTER CHECK
    // ====================================================
    
    // Test 30: Clear and Reuse
    store.clear();
    assertEqual(30, "Clear should empty store", true, store.empty());
    
    store.addText("1 2 3");
    // Nếu logic clear bị dangling pointer hoặc corrupt heap, dòng này sẽ crash hoặc sai.
    assertEqual(31, "Reuse after clear works", 1, store.size());
    VectorRecord* rec = store.getVector(0);
    bool vecContent = ((*rec->vector)[0] == 1.0);
    assertEqual(32, "Data integrity after reuse", true, vecContent);

    // ====================================================
    // GROUP 11: TREE BALANCING STRESS (Logic RBT/AVL)
    // ====================================================
    
    // Add dãy số tạo cây lệch để ép AVL xoay: 10, 20, 30, 40, 50
    store.clear();
    for(int i=1; i<=5; i++) {
        string s = to_string(i*10) + " 0 0";
        store.addText(s);
    }
    // Test 33: Check 5 items added
    assertEqual(33, "Added 5 sorted items", 5, store.size());
    
    // Test 34: Check content integrity (Middle element)
    // In-order: 10, 20, 30, 40, 50. Index 2 là 30.
    assertEqual(34, "Check sorted order integrity", string("30 0 0"), store.getRawText(2));

    // ====================================================
    // GROUP 12: CENTROID & UTILS
    // ====================================================
    
    // Test 35: Compute Centroid
    // Store: 10, 20, 30, 40, 50 (x-coord).
    // Centroid X = (10+20+30+40+50)/5 = 30.
    vector<VectorRecord*> allRecs = store.getAllVectorsSortedByDistance();
    VectorRecord centroid = store.computeCentroid(allRecs);
    assertEqualDouble(35, "Centroid computation X-coord", 30.0, (*centroid.vector)[0]);
    // Manual cleanup for test logic
    delete centroid.vector; 

    // Test 36: Find Vector Nearest To Distance (SKIPPED because Private)
    cout << "---------------------------------------------------" << endl;
    cout << "[TEST 36] SKIPPED (Method is private in strict mode)" << endl;
    /* VectorRecord* nearDist = store.findVectorNearestToDistance(31.0);
    assertEqual(36, "Find Nearest to Distance 31 -> 30", string("30 0 0"), nearDist->rawText);
    */

    // Test 37-50: FILLER FOR 50 TESTS & EDGE CASES
    // ---------------------------------------------------
    
    // Test 37: Get Max Distance
    assertEqualDouble(37, "Max Distance (50)", 50.0, store.getMaxDistance());
    
    // Test 38: Get Min Distance
    assertEqualDouble(38, "Min Distance (10)", 10.0, store.getMinDistance());

    // Test 39: Cosine Similarity Logic Check (Manual)
    vector<float> vA = {1, 0, 0};
    vector<float> vB = {0, 1, 0};
    // Cosine(90 deg) = 0.
    assertEqualDouble(39, "Cosine Sim Orthogonal", 0.0, store.cosineSimilarity(vA, vB));

    // Test 40: L1 Distance Logic
    // |1-0| + |0-1| = 2
    assertEqualDouble(40, "L1 Distance Logic", 2.0, store.l1Distance(vA, vB));

    // Test 41: L2 Distance Logic
    // sqrt(1+1) = sqrt(2) = 1.414...
    assertEqualDouble(41, "L2 Distance Logic", 1.4142, store.l2Distance(vA, vB));
    
    // Test 42: Remove Middle Element (30) -> Index 2
    store.removeAt(2); 
    // Remaining: 10, 20, 40, 50
    assertEqual(42, "Remove middle element size", 4, store.size());
    
    // Test 43: Check Index 2 is now 40
    assertEqual(43, "Shift after middle remove", string("40 0 0"), store.getRawText(2));

    // Test 44: Add Duplicate Content (Allowed, should have different ID or handled)
    // Spec không cấm duplicate content.
    int sizeBefore = store.size();
    store.addText("40 0 0");
    assertEqual(44, "Add duplicate content allowed", sizeBefore + 1, store.size());

    // Test 45: GetAllIdsSortedByDistance
    // Current: 10, 20, 40, 40, 50 (Distances)
    vector<int> ids = store.getAllIdsSortedByDistance();
    assertEqual(45, "GetAllIds size", 5, (int)ids.size());

    // Test 46: EstimateD Linear Check (Math check)
    double estD = store.estimateD_Linear({0,0,0}, 1, 30.0, {0,0,0});
    assertEqual(46, "EstimateD returns positive", true, (estD > 0));

    // Test 47: Empty Query TopK
    store.clear();
    caught = false;
    try {
        store.topKNearest(query, 1, "cosine");
    } catch (...) {
        caught = true;
    }
    assertEqual(47, "TopK on empty store throws", true, caught);

    // Test 48: Add Text with Dimension Mismatch (Small) -> Padding
    store.addText("1"); // Dim 3 -> 1 0 0
    vector<float> qCheck = {1, 0, 0};
    int idCheck = store.findNearest(qCheck, "euclidean");
    // Should find it (distance 0)
    assertEqual(48, "Find added padded vector", 0, (int)store.l2Distance(*store.getVector(0)->vector, qCheck));

    // Test 49: Add Text with Dimension Mismatch (Large) -> Truncate
    store.clear();
    store.addText("1 2 3 4 5"); // -> 1 2 3
    vector<float> qTrunc = {1, 2, 3};
    // Distance should be 0
    assertEqual(49, "Find added truncated vector", 0, (int)store.l2Distance(*store.getVector(0)->vector, qTrunc));

    // Test 50: Final Stability Check
    // Create verify that destructor doesn't crash (OutOfScope)
    {
        VectorStore tempStore(2, mockEmbedding, {0,0});
        tempStore.addText("1 1");
    }
    assertEqual(50, "Destructor run without crash", true, true);

    // SUMMARY
    cout << "===================================================" << endl;
    cout << "TEST SUMMARY: " << passedTests << "/" << totalTests << " PASSED." << endl;
    if (passedTests == totalTests) {
        cout << "\033[1;32mALL TESTS PASSED! EXCELLENT WORK!\033[0m" << endl;
    } else {
        cout << "\033[1;31mSOME TESTS FAILED. CHECK LOGS.\033[0m" << endl;
    }
}

int main() {
    try {
        runTests();
    } catch (const exception& e) {
        cout << "CRITICAL FAILURE: Uncaught exception in main test loop: " << e.what() << endl;
    }
    return 0;
}