
TrendingHashtags::TrendingHashtags(QWidget* parent)
    : QWidget(parent)
{
    setWindowTitle("Trending Hashtags Analyzer");
    resize(900, 850);


    // =====================================
    // TITLE
    // =====================================

    QLabel* title = new QLabel("Social Media Analyzer");

    title->setAlignment(Qt::AlignCenter);

    title->setStyleSheet(
        "font-size: 28px;"
        "font-weight: bold;"
        "color: #34483F;"
        "padding: 15px;"
    );


    // Subtitle
    QLabel* subtitle = new QLabel(
        "Find the Top K Trending Hashtags and Frequent Words"
    );

    subtitle->setAlignment(Qt::AlignCenter);

    subtitle->setStyleSheet(
        "font-size: 14px;"
        "color: #8A887E;"
        "padding: 10px;"
    );


    // =====================================
    // POSTS INPUT
    // =====================================

    QLabel* postLabel = new QLabel("Enter Social Media Posts:");

    postInput = new QTextEdit();

    postInput->setPlaceholderText(
        "Enter each post on a separate line..."
    );

    postInput->setMinimumHeight(130);
    postInput->setMaximumHeight(160);


    // =====================================
    // K INPUT
    // =====================================

    QLabel* kLabel = new QLabel("Enter K:");

    kInput = new QSpinBox();

    kInput->setRange(1, 100);
    kInput->setValue(5);
    kInput->setFixedWidth(110);


    // Analyze button
    analyzeButton = new QPushButton("Analyze");


    // =====================================
    // SAVED DATA SECTION
    // =====================================

    QLabel* savedLabel = new QLabel("SAVED DATA");

    savedLabel->setStyleSheet(
        "background-color: #34483F;"
        "color: white;"
        "padding: 12px;"
        "border-radius: 8px;"
        "font-size: 17px;"
        "font-weight: bold;"
    );


    // Show Saved Data button
    QPushButton* showSavedButton =
        new QPushButton("Show Saved Data");


    // Delete Saved Data button
    QPushButton* deleteSavedButton =
        new QPushButton("Delete Saved Data");

    deleteSavedButton->setStyleSheet(
        "QPushButton {"
        " background-color: #A65D5D;"
        " color: white;"
        " border: none;"
        " border-radius: 12px;"
        " padding: 12px 25px;"
        " font-size: 16px;"
        " font-weight: bold;"
        "}"

        "QPushButton:hover {"
        " background-color: #874747;"
        "}"
    );


    // Display saved data
    QTextEdit* savedDataDisplay = new QTextEdit();

    savedDataDisplay->setReadOnly(true);

    savedDataDisplay->setPlaceholderText(
        "Previously saved posts and results will appear here..."
    );

    savedDataDisplay->setMinimumHeight(150);
    savedDataDisplay->setMaximumHeight(220);


    // =====================================
    // HASHTAG SECTION
    // =====================================

    QLabel* hashtagLabel = new QLabel(
        "TOP K TRENDING HASHTAGS"
    );

    hashtagLabel->setStyleSheet(
        "background-color: #718675;"
        "color: white;"
        "padding: 12px;"
        "border-radius: 8px;"
        "font-size: 17px;"
        "font-weight: bold;"
    );


    hashtagTable = new QTableWidget(0, 2);

    hashtagTable->setHorizontalHeaderLabels(
        { "Hashtag", "Frequency" }
    );

    hashtagTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
    );

    hashtagTable->setAlternatingRowColors(true);

    hashtagTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
    );

    hashtagTable->setMinimumHeight(180);
    hashtagTable->setMaximumHeight(220);

    hashtagTable->verticalHeader()->setDefaultSectionSize(32);
    hashtagTable->horizontalHeader()->setMinimumHeight(40);


    // =====================================
    // WORD SECTION
    // =====================================

    QLabel* wordLabel = new QLabel(
        " TOP K FREQUENT WORDS"
    );

    wordLabel->setStyleSheet(
        "background-color: #B7A58A;"
        "color: white;"
        "padding: 12px;"
        "border-radius: 8px;"
        "font-size: 17px;"
        "font-weight: bold;"
    );


    wordTable = new QTableWidget(0, 2);

    wordTable->setHorizontalHeaderLabels(
        { "Word", "Frequency" }
    );

    wordTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
    );

    wordTable->setAlternatingRowColors(true);

    wordTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
    );

    wordTable->setMinimumHeight(180);
    wordTable->setMaximumHeight(220);

    wordTable->verticalHeader()->setDefaultSectionSize(32);
    wordTable->horizontalHeader()->setMinimumHeight(40);


    // =====================================
    // MAIN CONTENT LAYOUT
    // =====================================

    QWidget* contentWidget = new QWidget();

    QVBoxLayout* mainLayout = new QVBoxLayout(contentWidget);

    mainLayout->setContentsMargins(25, 20, 25, 20);
    mainLayout->setSpacing(14);


    // Title and subtitle
    mainLayout->addWidget(title);
    mainLayout->addWidget(subtitle);


    // Posts input
    mainLayout->addWidget(postLabel);
    mainLayout->addWidget(postInput);


    // K layout
    QHBoxLayout* kLayout = new QHBoxLayout();

    kLayout->setSpacing(15);

    kLayout->addWidget(kLabel);
    kLayout->addWidget(kInput);
    kLayout->addWidget(analyzeButton, 1);

    mainLayout->addLayout(kLayout);


    // Hashtag results
    mainLayout->addWidget(hashtagLabel);
    mainLayout->addWidget(hashtagTable);


    // Word results
    mainLayout->addWidget(wordLabel);
    mainLayout->addWidget(wordTable);


    // Saved data section
    mainLayout->addWidget(savedLabel);


    // Saved data buttons
    QHBoxLayout* savedButtonsLayout = new QHBoxLayout();

    savedButtonsLayout->setSpacing(15);

    savedButtonsLayout->addWidget(showSavedButton);
    savedButtonsLayout->addWidget(deleteSavedButton);

    mainLayout->addLayout(savedButtonsLayout);


    // Saved data display
    mainLayout->addWidget(savedDataDisplay);


    // =====================================
    // SCROLL AREA
    // =====================================

    QScrollArea* scrollArea = new QScrollArea();

    scrollArea->setWidget(contentWidget);

    scrollArea->setWidgetResizable(true);

    scrollArea->setHorizontalScrollBarPolicy(
        Qt::ScrollBarAsNeeded
    );

    scrollArea->setVerticalScrollBarPolicy(
        Qt::ScrollBarAsNeeded
    );


    QVBoxLayout* windowLayout = new QVBoxLayout(this);

    windowLayout->setContentsMargins(0, 0, 0, 0);

    windowLayout->addWidget(scrollArea);