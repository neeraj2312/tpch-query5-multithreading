#include "query5.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <thread>
#include <mutex>
#include <algorithm>
#include <map>
#include <vector>

using namespace std;

// Function to parse command line arguments
bool parseArgs(int argc, char* argv[], string& r_name, string& start_date, string& end_date, int& num_threads, string& table_path, string& result_path) {
    // parse command line args
    
    for (int i = 1; i < argc; i++) {
        string arg = argv[i];
        
        if (arg == "--r_name" && i + 1 < argc) {
            r_name = argv[i + 1];
            i++;
        }
        else if (arg == "--start_date" && i + 1 < argc) {
            start_date = argv[i + 1];
            i++;
        }
        else if (arg == "--end_date" && i + 1 < argc) {
            end_date = argv[i + 1];
            i++;
        }
        else if (arg == "--threads" && i + 1 < argc) {
            num_threads = stoi(argv[i + 1]);
            i++;
        }
        else if (arg == "--table_path" && i + 1 < argc) {
            table_path = argv[i + 1];
            i++;
        }
        else if (arg == "--result_path" && i + 1 < argc) {
            result_path = argv[i + 1];
            i++;
        }
        else {
            cerr << "Unknown or incomplete argument: " << arg << endl;
            return false;
        }
    }
    
    // make sure we have everything
    if (r_name.empty() || start_date.empty() || end_date.empty() || 
        num_threads <= 0 || table_path.empty() || result_path.empty()) {
        cerr << "Error: Missing required arguments!" << endl;
        cerr << "Usage: --r_name REGION --start_date YYYY-MM-DD --end_date YYYY-MM-DD --threads N --table_path PATH --result_path PATH" << endl;
        return false;
    }
    
    cout << "Arguments parsed successfully:" << endl;
    cout << "  Region: " << r_name << endl;
    cout << "  Date range: " << start_date << " to " << end_date << endl;
    cout << "  Threads: " << num_threads << endl;
    cout << "  Table path: " << table_path << endl;
    cout << "  Result path: " << result_path << endl;
    
    return true;
}

// read a tbl file and parse it
bool readTableFile(const string& filepath, const vector<string>& columns, vector<map<string, string>>& data) {
    ifstream f(filepath);
    if (!f.is_open()) {
        cerr << "Error: Cannot open file " << filepath << endl;
        return false;
    }
    
    string line;
    while (getline(f, line)) {
        if (line.empty()) continue; 
        
        map<string, string> row;
        stringstream ss(line);
        string field;
        int col_index = 0;
        

        while (getline(ss, field, '|') && col_index < columns.size()) {
            row[columns[col_index]] = field;
            col_index++;
        }
        
        data.push_back(row);
    }
    
    f.close();
    return true;
}

// Function to read TPCH data from the specified paths
bool readTPCHData(const string& table_path, vector<map<string, string>>& customer_data, vector<map<string, string>>& orders_data, vector<map<string, string>>& lineitem_data, vector<map<string, string>>& supplier_data, vector<map<string, string>>& nation_data, vector<map<string, string>>& region_data) {
    
    // Define column names for each table (according to TPC-H schema)
    vector<string> customer_columns = {"c_custkey", "c_name", "c_address", "c_nationkey", "c_phone", "c_acctbal", "c_mktsegment", "c_comment"};
    vector<string> orders_columns = {"o_orderkey", "o_custkey", "o_orderstatus", "o_totalprice", "o_orderdate", "o_orderpriority", "o_clerk", "o_shippriority", "o_comment"};
    vector<string> lineitem_columns = {"l_orderkey", "l_linenumber", "l_partkey", "l_suppkey", "l_quantity", "l_extendedprice", "l_discount", "l_tax", "l_returnflag", "l_linestatus", "l_shipdate", "l_commitdate", "l_receiptdate", "l_shipinstruct", "l_shipmode", "l_comment"};
    vector<string> supplier_columns = {"s_suppkey", "s_name", "s_address", "s_nationkey", "s_phone", "s_acctbal", "s_comment"};
    vector<string> nation_columns = {"n_nationkey", "n_name", "n_regionkey", "n_comment"};
    vector<string> region_columns = {"r_regionkey", "r_name", "r_comment"};
    
  
    cout << "Loading TPC-H data files..." << endl;
    
    cout << "  Reading customer.tbl..." << endl;
    if (!readTableFile(table_path + "/customer.tbl", customer_columns, customer_data)) {
        return false;
    }
    
    cout << "  Reading orders.tbl..." << endl;
    if (!readTableFile(table_path + "/orders.tbl", orders_columns, orders_data)) {
        return false;
    }
    
    cout << "  Reading lineitem.tbl..." << endl;
    if (!readTableFile(table_path + "/lineitem.tbl", lineitem_columns, lineitem_data)) {
        return false;
    }
    
    cout << "  Reading supplier.tbl..." << endl;
    if (!readTableFile(table_path + "/supplier.tbl", supplier_columns, supplier_data)) {
        return false;
    }
    
    cout << "  Reading nation.tbl..." << endl;
    if (!readTableFile(table_path + "/nation.tbl", nation_columns, nation_data)) {
        return false;
    }
    
    cout << "  Reading region.tbl..." << endl;
    if (!readTableFile(table_path + "/region.tbl", region_columns, region_data)) {
        return false;
    }
    
    // Display loaded data summary
    cout << "Data loading completed successfully:" << endl;
    cout << "  Customers: " << customer_data.size() << " records" << endl;
    cout << "  Orders: " << orders_data.size() << " records" << endl;
    cout << "  Line Items: " << lineitem_data.size() << " records" << endl;
    cout << "  Suppliers: " << supplier_data.size() << " records" << endl;
    cout << "  Nations: " << nation_data.size() << " records" << endl;
    cout << "  Regions: " << region_data.size() << " records" << endl;
    
    return true;
}

// Function to execute TPCH Query 5 using multithreading
bool executeQuery5(const string& r_name, const string& start_date, const string& end_date, int num_threads, const vector<map<string, string>>& customer_data, const vector<map<string, string>>& orders_data, const vector<map<string, string>>& lineitem_data, const vector<map<string, string>>& supplier_data, const vector<map<string, string>>& nation_data, const vector<map<string, string>>& region_data, map<string, double>& results) {
    
    cout << "Starting Query 5 execution with " << num_threads << " threads..." << endl;
    
    cout << "Building lookup tables..." << endl;
    
    // region mapping
    map<string, string> regions;
    for (int i = 0; i < region_data.size(); i++) {
        string rkey = region_data[i].at("r_regionkey");
        string rname = region_data[i].at("r_name");
        regions[rkey] = rname;
    }
    
    // nation info - store both name and region
    map<string, pair<string, string>> nations;
    for (int i = 0; i < nation_data.size(); i++) {
        string nkey = nation_data[i].at("n_nationkey");
        string nname = nation_data[i].at("n_name");
        string rkey = nation_data[i].at("n_regionkey");
        nations[nkey] = make_pair(nname, rkey);
    }
    
    // customer to nation mapping
    map<string, string> cust_nations;
    for (int i = 0; i < customer_data.size(); i++) {
        string ckey = customer_data[i].at("c_custkey");
        string nkey = customer_data[i].at("c_nationkey");
        cust_nations[ckey] = nkey;
    }
    
    // supplier to nation mapping
    map<string, string> supp_nations;
    for (int i = 0; i < supplier_data.size(); i++) {
        string skey = supplier_data[i].at("s_suppkey");
        string nkey = supplier_data[i].at("s_nationkey");
        supp_nations[skey] = nkey;
    }
    
    // order info - customer and date
    map<string, pair<string, string>> order_info;
    for (int i = 0; i < orders_data.size(); i++) {
        string okey = orders_data[i].at("o_orderkey");
        string ckey = orders_data[i].at("o_custkey");
        string odate = orders_data[i].at("o_orderdate");
        order_info[okey] = make_pair(ckey, odate);
    }
    
    // find the region we want
    string target_region_key = "";
    for (auto it = regions.begin(); it != regions.end(); it++) {
        if (it->second == r_name) {
            target_region_key = it->first;
            break;
        }
    }
    
    if (target_region_key.empty()) {
        cerr << "Error: Region '" << r_name << "' not found!" << endl;
        return false;
    }
    
    // get all nations in this region
    vector<string> target_nations;
    for (auto it = nations.begin(); it != nations.end(); it++) {
        if (it->second.second == target_region_key) {
            target_nations.push_back(it->first);
        }
    }
    
    cout << "Found " << target_nations.size() << " nations in region " << r_name << endl;
    cout << "Processing " << lineitem_data.size() << " line items..." << endl;
    
    // now do the actual work with multiple threads
    vector<map<string, double>> thread_results(num_threads);
    vector<thread> threads;
    
    // split work among threads
    int total_items = lineitem_data.size();
    int chunk_size = total_items / num_threads;
    int leftover = total_items % num_threads;
    
    int start_idx = 0;
    for (int t = 0; t < num_threads; t++) {
        int end_idx = start_idx + chunk_size;
        if (t < leftover) {
            end_idx++;
        }
        
        threads.push_back(thread([=, &thread_results, &lineitem_data, &order_info, &cust_nations, &supp_nations, &nations, &target_nations]() {
            // process line items for this thread
            for (int i = start_idx; i < end_idx; i++) {
                map<string, string> item = lineitem_data[i];
                
                // get order details
                string order_key = item.at("l_orderkey");
                if (order_info.find(order_key) == order_info.end()) continue;
                
                string cust_key = order_info.at(order_key).first;
                string order_date = order_info.at(order_key).second;
                
                // check date range
                if (order_date < start_date || order_date >= end_date) continue;
                
                // get customer's nation
                if (cust_nations.find(cust_key) == cust_nations.end()) continue;
                string cust_nation = cust_nations.at(cust_key);
                
                // get supplier's nation
                string supp_key = item.at("l_suppkey");
                if (supp_nations.find(supp_key) == supp_nations.end()) continue;
                string supp_nation = supp_nations.at(supp_key);
                
                // must be same nation (local supply)
                if (cust_nation != supp_nation) continue;
                
                // check if this nation is in our target region
                bool found = false;
                for (int n = 0; n < target_nations.size(); n++) {
                    if (target_nations[n] == cust_nation) {
                        found = true;
                        break;
                    }
                }
                if (!found) continue;
                
                // get the nation name
                if (nations.find(cust_nation) == nations.end()) continue;
                string nation_name = nations.at(cust_nation).first;
                
                // calculate revenue
                double price = stod(item.at("l_extendedprice"));
                double disc = stod(item.at("l_discount"));
                double revenue = price * (1.0 - disc);
                
                // add to this thread's results
                thread_results[t][nation_name] += revenue;
            }
        }));
        
        start_idx = end_idx;
    }
    
    // wait for threads to finish
    for (int t = 0; t < num_threads; t++) {
        threads[t].join();
    }
    
    // combine all thread results
    cout << "Merging results from " << num_threads << " threads..." << endl;
    map<string, double> final_results;
    
    for (int t = 0; t < num_threads; t++) {
        for (auto it = thread_results[t].begin(); it != thread_results[t].end(); it++) {
            final_results[it->first] += it->second;
        }
    }
    
    results = final_results;
    
    cout << "Query 5 execution completed!" << endl;
    cout << "Found revenue for " << results.size() << " nations" << endl;
    
    return true;
}

// write results to file and console
bool outputResults(const string& result_path, const map<string, double>& results) {
    if (results.empty()) {
        cout << "No results to output." << endl;
        return true;
    }
    
    cout << "Writing results to " << result_path << "..." << endl;
    
    // convert to vector so we can sort it
    vector<pair<string, double>> result_list;
    
    for (auto it = results.begin(); it != results.end(); it++) {
        result_list.push_back(make_pair(it->first, it->second));
    }
    
    // simple bubble sort by revenue (highest first)
    for (int i = 0; i < result_list.size(); i++) {
        for (int j = i + 1; j < result_list.size(); j++) {
            if (result_list[i].second < result_list[j].second) {
                // swap them
                pair<string, double> temp = result_list[i];
                result_list[i] = result_list[j];
                result_list[j] = temp;
            }
        }
    }
    
    // write to file
    ofstream outfile(result_path);
    if (!outfile.is_open()) {
        cerr << "Error: Cannot create output file " << result_path << endl;
        return false;
    }
    
    outfile << "Nation Name\tRevenue" << endl;
    outfile << "===========================" << endl;
    
    for (int i = 0; i < result_list.size(); i++) {
        string name = result_list[i].first;
        double rev = result_list[i].second;
        
        outfile << name << "\t" << fixed;
        outfile.precision(2);
        outfile << rev << endl;
    }
    
    outfile.close();
    
    // also show on screen
    cout << "Query Results (sorted by revenue desc):" << endl;
    cout << "===========================" << endl;
    
    for (int i = 0; i < result_list.size(); i++) {
        string name = result_list[i].first;
        double rev = result_list[i].second;
        
        cout << name << "\t" << fixed;
        cout.precision(2);
        cout << rev << endl;
    }
    
    cout << endl;
    cout << "Results successfully written to: " << result_path << endl;
    
    return true;
} 