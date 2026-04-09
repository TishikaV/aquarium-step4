/**
* @file AquariumTest.cpp
 * @author Tishika Vashisth
 */

#include <pch.h>
#include <Aquarium.h>
#include <FishBeta.h>
#include <FishNemo.h>
#include <FishBubbles.h>
#include <DecorCastle.h>

#include <regex>
#include <string>
#include <fstream>
#include <streambuf>
#include <wx/filename.h>
#include <gtest/gtest.h>

using namespace std;

const unsigned int RandomSeed = 1238197374;

class AquariumTest : public ::testing::Test {
protected:
    wxString TempPath()
    {
        auto path = wxFileName::GetTempDir() + L"/aquarium";
        if(!wxFileName::DirExists(path))
        {
            wxFileName::Mkdir(path);
        }

        return path;
    }

    wstring ReadFile(const wxString &filename)
    {
        ifstream t(filename.ToStdString());
        wstring str((istreambuf_iterator<char>(t)),
                istreambuf_iterator<char>());

        return str;
    }

    void TestEmpty(wxString filename)
    {
        cout << "Temp file: " << filename << endl;

        auto xml = ReadFile(filename);
        wcout << xml << endl;

        ASSERT_TRUE(regex_search(xml, wregex(L"<\\?xml.*\\?>")));
        ASSERT_TRUE(regex_search(xml, wregex(L"<aqua/>")));
    }

    void PopulateThreeBetas(Aquarium *aquarium)
    {
        aquarium->GetRandom().seed(RandomSeed);

        auto fish1 = make_shared<FishBeta>(aquarium);
        aquarium->Add(fish1);
        fish1->SetLocation(100, 200);

        auto fish2 = make_shared<FishBeta>(aquarium);
        aquarium->Add(fish2);
        fish2->SetLocation(400, 400);

        auto fish3 = make_shared<FishBeta>(aquarium);
        aquarium->Add(fish3);
        fish3->SetLocation(600, 100);
    }

    void PopulateAllTypes(Aquarium *aquarium)
    {
        aquarium->GetRandom().seed(RandomSeed);

        auto beta = make_shared<FishBeta>(aquarium);
        aquarium->Add(beta);
        beta->SetLocation(100, 200);

        auto nemo = make_shared<FishNemo>(aquarium);
        aquarium->Add(nemo);
        nemo->SetLocation(400, 400);

        auto bubbles = make_shared<FishBubbles>(aquarium);
        aquarium->Add(bubbles);
        bubbles->SetLocation(600, 100);

        auto castle = make_shared<DecorCastle>(aquarium);
        aquarium->Add(castle);
        castle->SetLocation(800, 300);
    }

    void TestThreeBetas(wxString filename)
    {
        cout << "Temp file: " << filename << endl;

        auto xml = ReadFile(filename);
        wcout << xml << endl;

        ASSERT_TRUE(regex_search(xml, wregex(L"<aqua><item.*<item.*<item.*</aqua>")));
        ASSERT_TRUE(regex_search(xml, wregex(L"<item x=\"100\" y=\"200\"")));
        ASSERT_TRUE(regex_search(xml, wregex(L"<item x=\"400\" y=\"400\"")));
        ASSERT_TRUE(regex_search(xml, wregex(L"<item x=\"600\" y=\"100\"")));

        ASSERT_TRUE(regex_search(xml,
                wregex(L"<aqua><item.* type=\"beta\"/>.*<item.* type=\"beta\"/>.*<item.* type=\"beta\"/></aqua>")));

        // Ensure speed attributes exist (beta items)
        ASSERT_TRUE(regex_search(xml, wregex(L"<item x=\"100\" y=\"200\".*speedx=\".*\".*speedy=\".*\".*type=\"beta\"")));
    }

    void TestAllTypes(wxString filename)
    {
        cout << "Temp file: " << filename << endl;

        auto xml = ReadFile(filename);
        wcout << xml << endl;

        ASSERT_TRUE(regex_search(xml, wregex(L"<aqua><item.*<item.*<item.*<item.*</aqua>")));

        ASSERT_TRUE(regex_search(xml, wregex(L"<item x=\"100\" y=\"200\".*type=\"beta\"")));
        ASSERT_TRUE(regex_search(xml, wregex(L"<item x=\"400\" y=\"400\".*type=\"nemo\"")));
        ASSERT_TRUE(regex_search(xml, wregex(L"<item x=\"600\" y=\"100\".*type=\"bubbles\"")));
        ASSERT_TRUE(regex_search(xml, wregex(L"<item x=\"800\" y=\"300\".*type=\"castle\"")));

        // Speed attributes should exist for fish, not for castle
        ASSERT_TRUE(regex_search(xml, wregex(L"<item x=\"100\" y=\"200\".*speedx=\".*\".*speedy=\".*\".*type=\"beta\"")));
        ASSERT_TRUE(regex_search(xml, wregex(L"<item x=\"400\" y=\"400\".*speedx=\".*\".*speedy=\".*\".*type=\"nemo\"")));
        ASSERT_TRUE(regex_search(xml, wregex(L"<item x=\"600\" y=\"100\".*speedx=\".*\".*speedy=\".*\".*type=\"bubbles\"")));
    }
};

TEST_F(AquariumTest, Construct)
{
    Aquarium aquarium;
}

TEST_F(AquariumTest, HitTest) {
    Aquarium aquarium;

    ASSERT_EQ(aquarium.HitTest(100, 200), nullptr) <<
        L"Testing empty aquarium";

    shared_ptr<FishBeta> fish1 = make_shared<FishBeta>(&aquarium);
    aquarium.Add(fish1);
    fish1->SetLocation(100, 200);

    ASSERT_TRUE(aquarium.HitTest(100, 200) == fish1) <<
          L"Testing fish at 100, 200";
}

TEST_F(AquariumTest, Clear)
{
    Aquarium aquarium;
    PopulateAllTypes(&aquarium);

    aquarium.Clear();

    ASSERT_EQ(aquarium.HitTest(100, 200), nullptr);
    ASSERT_EQ(aquarium.HitTest(400, 400), nullptr);
    ASSERT_EQ(aquarium.HitTest(600, 100), nullptr);
    ASSERT_EQ(aquarium.HitTest(800, 300), nullptr);
}

TEST_F(AquariumTest, Save) {
    auto path = TempPath();

    Aquarium aquarium;

    auto file1 = path + L"/test1.aqua";
    aquarium.Save(file1);
    TestEmpty(file1);

    PopulateThreeBetas(&aquarium);

    auto file2 = path + L"/test2.aqua";
    aquarium.Save(file2);
    TestThreeBetas(file2);

    Aquarium aquarium3;
    PopulateAllTypes(&aquarium3);

    auto file3 = path + L"/test3.aqua";
    aquarium3.Save(file3);
    TestAllTypes(file3);
}

TEST_F(AquariumTest, Load) {
    auto path = TempPath();

    Aquarium aquarium;
    Aquarium aquarium2;

    auto file1 = path + L"/test1.aqua";
    aquarium.Save(file1);

    TestEmpty(file1);

    aquarium2.Load(file1);
    aquarium2.Save(file1);
    TestEmpty(file1);

    PopulateThreeBetas(&aquarium);

    auto file2 = path + L"/test2.aqua";
    aquarium.Save(file2);

    TestThreeBetas(file2);

    aquarium2.Load(file2);
    aquarium2.Save(file2);
    TestThreeBetas(file2);

    Aquarium aquarium3;
    PopulateAllTypes(&aquarium3);

    auto file3 = path + L"/test3.aqua";
    aquarium3.Save(file3);

    TestAllTypes(file3);

    aquarium2.Load(file3);
    aquarium2.Save(file3);
    TestAllTypes(file3);
}
