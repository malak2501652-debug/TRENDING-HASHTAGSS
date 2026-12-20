void TrendingHashtags::analyzePosts()
{
    unordered_map<string, int> hashtags;
    unordered_map<string, int> words;


    // Get all posts
    string allPosts = postInput->toPlainText().toStdString();


    if (allPosts.empty() ||
        allPosts.find_first_not_of(" \n\r\t") == string::npos)
    {
        QMessageBox::warning(
            this,
            "Warning",
            "Please enter some posts first."
        );

        return;
    }


    stringstream postStream(allPosts);

    string post;


    // Read posts line by line
    while (getline(postStream, post))
    {
        stringstream ss(post);

        string token;


        // Read each word
        while (ss >> token)
        {
            string clean = "";


            // Remove punctuation and convert to lowercase
            for (int j = 0; j < token.length(); j++)
            {
                char c = token[j];

                if (isalnum((unsigned char)c) || c == '#')
                {
                    clean += tolower((unsigned char)c);
                }
            }


            if (clean.empty())
                continue;


            // Count hashtags
            if (clean[0] == '#' && clean.length() > 1)
            {
                hashtags[clean]++;
            }


            // Count normal words
            else if (clean[0] != '#')
            {
                words[clean]++;
            }
        }
    }


    // Get K
    int k = kInput->value();


    //  Top K hashtags and words
    vector<Item> topHashtags = getTopK(hashtags, k);

    vector<Item> topWords = getTopK(words, k);


    // Clear 
    hashtagTable->setRowCount(0);

    wordTable->setRowCount(0);


    // Display hashtags
    for (int i = 0; i < topHashtags.size(); i++)
    {
        int row = hashtagTable->rowCount();

        hashtagTable->insertRow(row);


        hashtagTable->setItem(
            row, 0,
            new QTableWidgetItem(
                QString::fromStdString(topHashtags[i].second)
            )
        );


        hashtagTable->setItem(
            row, 1,
            new QTableWidgetItem(
                QString::number(topHashtags[i].first)
            )
        );
    }


    // Display words
    for (int i = 0; i < topWords.size(); i++)
    {
        int row = wordTable->rowCount();

        wordTable->insertRow(row);


        wordTable->setItem(
            row, 0,
            new QTableWidgetItem(
                QString::fromStdString(topWords[i].second)
            )
        );


        wordTable->setItem(
            row, 1,
            new QTableWidgetItem(
                QString::number(topWords[i].first)
            )
        );
    }
}


// Destructor
TrendingHashtags::~TrendingHashtags()
{
}