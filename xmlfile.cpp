#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>
class Parameter {
private:
    std::string name;
    std::string value;
public:
    Parameter(std::string n, std::string v) : name(n), value(v) {}
    std::string getName() const { return name; }
    std::string getValue() const { return value; }
};

class ActionParamsDocument {
private:
    std::string version;
    std::vector<Parameter> parameters;
public:
    ActionParamsDocument(std::string ver) : version(ver) {}
    void addParameter(const std::string& name, const std::string& value) {
        parameters.push_back(Parameter(name, value));
    }
    void saveToFile(const std::string& filename) const {
        std::ofstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Unable to open xml file : "  );
        
        }
        file << "<?xml version=\"1.0\"?>\n";
        file << "<ActionParams version=\"" << version << "\">\n";
        for (const auto& p : parameters) {
            file << "    <Parameter ParamName=\"" << p.getName()
                 << "\" ParamValue=\"" << p.getValue() << "\"/>\n";
        }
        file << "</ActionParams>\n";
        file.close();
        std::cout << "Saved successfully to " << filename << std::endl;
    }
};

int main() {
    try { 
        ActionParamsDocument doc("Composer 2.0");

        doc.addParameter("DBSkipRecords", "1");
        doc.addParameter("DBStripLeadSpaces", "true");
        doc.addParameter("DBStripTrailSpaces", "true");
        doc.addParameter("DBStripQuotes", "true");
        doc.addParameter("PrintAction", "Range");
        doc.addParameter("PrintType", "Sheets");
        doc.addParameter("PrintRangeFrom", "1");
        doc.addParameter("PrintRangeTo", "10");
        doc.addParameter("PDFNonImposed", "true");
        doc.addParameter("CreateJobStage", "");
        doc.addParameter("PrintCopies", "1");
        doc.addParameter("CreateJobIndex", "1");
        doc.addParameter("CreateJobCount", "1");
        doc.addParameter("lastInstanceOfLastJob", "true");
        doc.addParameter("SplitsCommonUuid", "1200179f-814f-4eda-aad1-84cf46898413");
        doc.addParameter("PaperSize", "From impp");
        doc.addParameter("JobOutputFormat", "pdf");
        doc.addParameter("JobOutputType", "fast");
        doc.addParameter("UniqueJobID", "141558381");
        doc.addParameter("PDFPreset", "[High Quality Print]");
        doc.addParameter("cleanuptempdata", "false");
        doc.addParameter("usehpdassets", "false");
        doc.addParameter("OnMissingImages", "Warn");
        doc.addParameter("OnMissingFonts", "Warn");
        doc.addParameter("pdfvttype", "plain");

        doc.saveToFile("ActionParams.xml");
    }
    catch (const std::runtime_error& e) {
        std::cerr<< "runtime error: "<< e.what()<<std::endl;
        return 1;
    }
    catch (const std::exception& e) {
        std::cerr<<"exception "<<e.what()<<std::endl;
        return 1;
    }
    return 0;
}