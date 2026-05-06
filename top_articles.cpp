#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;
using namespace std;

struct Article

{
    string name;
    int comments;
};

size_t WriteCallback(void *contents, size_t size, size_t nmemb, string *userp)
{
    userp->append((char *)contents, size * nmemb);
    return size * nmemb;
}

string fetchTopArticles(const string &url)
{
    CURL *curl;
    string response;
    curl = curl_easy_init();

    if (curl)
    {

        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        CURLcode res = curl_easy_perform(curl);
        if (res != CURLE_OK)
        {
            cerr << "curl_easy_perform() failed: " << curl_easy_strerror(res) << endl;
        }
        curl_easy_cleanup(curl);
    }

    return response;
}

vector<string> topArticles(int limit)
{

    vector<Article> articles;

    string url = "https://jsonmock.hackerrank.com/api/articles?page=";

    json firstPage = json::parse(fetchTopArticles(url + "1"));
    int totalPages = firstPage["total_pages"];

    for (int page = 1; page <= totalPages; ++page)
    {
        json pageData = (page == 1) ? firstPage : json::parse(fetchTopArticles(url + to_string(page)));

        for (const auto &item : pageData["data"])
        {
            string name = "";
            if (!item["title"].is_null())
                name = item["title"].get<string>();
            else if (!item["story_title"].is_null())
                name = item["story_title"].get<string>();
            else
                continue;

            int comments = item["num_comments"].is_null() ? 0 : item["num_comments"].get<int>();
            articles.push_back({name, comments});
        }
    }

    sort(articles.begin(), articles.end(), [](const Article &a, const Article &b)
         {
        if (a.comments != b.comments)
            return a.comments > b.comments;
        return a.name > b.name; });

    vector<string> topArticleNames;
    for (int i = 0; i < limit && i < (int)articles.size(); ++i)

    {
        topArticleNames.push_back(articles[i].name);
    }

    return topArticleNames;
}


int main(){
    vector<string> top = topArticles(10);
    for(auto & s : top){
        cout << s << endl;
    }
    return 0;
};
