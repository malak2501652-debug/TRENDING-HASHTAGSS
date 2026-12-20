// =====================================
    // SHOW SAVED DATA
    // =====================================

connect(showSavedButton, &QPushButton::clicked, this, [=]()
    {
        // Open binary file for reading
        ifstream file("saved_data.bin", ios::binary);


        if (!file)
        {
            savedDataDisplay->setText("No saved data found.");
            return;
        }


        savedDataDisplay->clear();


        // Function to read a string
        auto readString = [&](string& str) -> bool
            {
                uint32_t length;

                if (!file.read((char*)&length, sizeof(length)))
                    return false;

                str.resize(length);

                if (length > 0)
                {
                    if (!file.read(&str[0], length))
                        return false;
                }

                return true;
            };


        int record = 1;


        // Read all records
        while (true)
        {
            string posts;


            // Read posts
            if (!readString(posts))
                break;


            int k;

            if (!file.read((char*)&k, sizeof(k)))
                break;


            savedDataDisplay->append(
                "========== RECORD " +
                QString::number(record) +
                " =========="
            );


            // Display posts
            savedDataDisplay->append("Posts:");

            savedDataDisplay->append(
                QString::fromStdString(posts)
            );


            savedDataDisplay->append(
                "K = " + QString::number(k)
            );


            // Read hashtags
            int hashtagCount;

            if (!file.read(
                (char*)&hashtagCount,
                sizeof(hashtagCount)))
                break;


            savedDataDisplay->append("\nTop Hashtags:");


            for (int i = 0; i < hashtagCount; i++)
            {
                string hashtag;
                int frequency;

                if (!readString(hashtag))
                    break;

                if (!file.read(
                    (char*)&frequency,
                    sizeof(frequency)))
                    break;

                savedDataDisplay->append(
                    QString::fromStdString(hashtag) +
                    " : " + QString::number(frequency)
                );
            }


            if (!file)
                break;


            // Read frequent words
            int wordCount;

            if (!file.read(
                (char*)&wordCount,
                sizeof(wordCount)))
                break;


            savedDataDisplay->append("\nTop Frequent Words:");


            for (int i = 0; i < wordCount; i++)
            {
                string word;
                int frequency;

                if (!readString(word))
                    break;

                if (!file.read(
                    (char*)&frequency,
                    sizeof(frequency)))
                    break;

                savedDataDisplay->append(
                    QString::fromStdString(word) +
                    " : " + QString::number(frequency)
                );
            }


            if (!file)
                break;


            savedDataDisplay->append("\n");

            record++;
        }


        file.close();


        if (record == 1)
        {
            savedDataDisplay->setText(
                "No valid saved records found."
            );
        }

    });


// =====================================
// DELETE ALL SAVED DATA
// =====================================

connect(deleteSavedButton, &QPushButton::clicked, this, [=]()
    {
        QMessageBox::StandardButton reply;


        reply = QMessageBox::question(
            this,
            "Delete Saved Data",
            "Are you sure you want to delete all saved posts and results?",
            QMessageBox::Yes | QMessageBox::No
        );


        if (reply == QMessageBox::Yes)
        {
            // Clear binary file
            ofstream file(
                "saved_data.bin",
                ios::binary | ios::trunc
            );


            if (file)
            {
                file.close();

                savedDataDisplay->clear();


                QMessageBox::information(
                    this,
                    "Success",
                    "All saved data has been deleted."
                );
            }
            else
            {
                QMessageBox::warning(
                    this,
                    "Error",
                    "Could not delete saved data."
                );
            }
        }

    });

}