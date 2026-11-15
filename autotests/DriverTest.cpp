/* This file is part of the KDE project
   Copyright (C) 2015 Jarosław Staniek <staniek@kde.org>

   This program is free software; you can redistribute it and/or
   modify it under the terms of the GNU Library General Public
   License as published by the Free Software Foundation; either
   version 2 of the License, or (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Library General Public License for more details.

   You should have received a copy of the GNU Library General Public License
   along with this program; see the file COPYING.  If not, write to
   the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301, USA.
*/

#include "DriverTest.h"

#include <KDbDriver>
#include <KDbDriverManager>
#include <KDbDriverMetaData>

#include <QRegularExpression>
#include <QTest>

QTEST_GUILESS_MAIN(DriverTest)

void DriverTest::initTestCase()
{
}

void DriverTest::testDriverManager()
{
    QVERIFY(utils.testDriverManager());
}

void DriverTest::testSqliteDriver()
{
    QVERIFY(utils.testSqliteDriver());
}

void DriverTest::testOldDriverIds_data()
{
    QTest::addColumn<QString>("id");
    QTest::addColumn<QString>("expectedId");
    // The id named in the deprecation warning; empty if no warning is expected.
    QTest::addColumn<QString>("warnedId");
    QTest::newRow("current id") << "kdb_sqlitedriver" << "kdb_sqlitedriver" << QString();
    QTest::newRow("current id, upper case") << "KDB_SQLITEDRIVER" << "kdb_sqlitedriver" << QString();
    QTest::newRow("old id") << "org.kde.kdb.sqlite" << "kdb_sqlitedriver" << "kdb_sqlitedriver";
    QTest::newRow("old id, upper case") << "ORG.KDE.KDB.SQLITE" << "kdb_sqlitedriver" << "kdb_sqlitedriver";
    QTest::newRow("old id, unknown driver") << "org.kde.kdb.nosuch" << QString() << "kdb_nosuchdriver";
    QTest::newRow("old prefix only") << "org.kde.kdb." << QString() << "kdb_driver";
    QTest::newRow("empty id") << QString() << QString() << QString();
}

void DriverTest::testOldDriverIds()
{
    QFETCH(QString, id);
    QFETCH(QString, expectedId);
    QFETCH(QString, warnedId);
    KDbDriverManager manager;
    if (!warnedId.isEmpty()) {
        // One warning from driverMetaData(), one from driver().
        const QString warning = QStringLiteral("Driver id \"%1\" is deprecated, use \"%2\"").arg(id, warnedId);
        QTest::ignoreMessage(QtWarningMsg, qPrintable(warning));
        QTest::ignoreMessage(QtWarningMsg, qPrintable(warning));
    } else {
#if QT_VERSION >= QT_VERSION_CHECK(6, 3, 0)
        QTest::failOnWarning(QRegularExpression(QStringLiteral("deprecated")));
#endif
    }
    const KDbDriverMetaData *metaData = manager.driverMetaData(id);
    KDbDriver *driver = manager.driver(id);
    if (expectedId.isEmpty()) {
        QVERIFY(!metaData);
        QVERIFY(!driver);
        QVERIFY(manager.result().isError());
    } else {
        QVERIFY(metaData);
        QCOMPARE(metaData->id(), expectedId);
        QVERIFY(driver);
        QCOMPARE(driver->metaData()->id(), expectedId);
    }
}

void DriverTest::cleanupTestCase()
{
}
