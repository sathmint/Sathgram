#include "sathgram/sathgram_mod.h"
#include "ui/widgets/buttons.h"
#include "ui/vertical_list.h"
#include "settings/settings_common.h"
#include "data/data_user.h"
#include "styles/style_settings.h"
#include "styles/style_layers.h"
#include <QJsonObject>
#include <QJsonDocument>
#include <QFile>
#include <QDir>

namespace Sathgram {

Mod &Mod::Instance() {
    static Mod instance;
    return instance;
}

void Mod::load() {
    QFile file(configPath());
    if (!file.open(QIODevice::ReadOnly)) return;
    const auto obj = QJsonDocument::fromJson(file.readAll()).object();

    _showBadge = obj.value("showBadge").toBool(true);
    _fakeWallet = obj.value("fakeWallet").toBool(false);
    _balanceText = obj.value("balanceText").toString("2 450.00 TON (~$13 200)");
    _fakeNft = obj.value("fakeNft").toBool(false);
    _nftCount = obj.value("nftCount").toInt(18);
    _saveDeleted = obj.value("saveDeleted").toBool(true);
    _showPeerId = obj.value("showPeerId").toBool(true);
    _confirmCalls = obj.value("confirmCalls").toBool(true);
    _hideStories = obj.value("hideStories").toBool(false);
    _disableNextChannel = obj.value("disableNextChannel").toBool(true);
}

void Mod::save() const {
    QDir().mkpath("tdata");
    QJsonObject obj;
    obj["showBadge"] = _showBadge;
    obj["fakeWallet"] = _fakeWallet;
    obj["balanceText"] = _balanceText;
    obj["fakeNft"] = _fakeNft;
    obj["nftCount"] = _nftCount;
    obj["saveDeleted"] = _saveDeleted;
    obj["showPeerId"] = _showPeerId;
    obj["confirmCalls"] = _confirmCalls;
    obj["hideStories"] = _hideStories;
    obj["disableNextChannel"] = _disableNextChannel;

    QFile file(configPath());
    if (file.open(QIODevice::WriteOnly)) {
        file.write(QJsonDocument(obj).toJson());
    }
}

void Mod::buildSettingsMenu(not_null<Ui::VerticalLayout*> container) {
    auto addToggle = [&](const QString &title, bool initial, auto setter) {
        const auto btn = container->add(object_ptr<Ui::SettingsButton>(
            container,
            rpl::single(title),
            st::settingsButtonNoIcon
        ));
        btn->toggleOn(rpl::single(initial));
        btn->toggledValue() | rpl::on_next([this, setter](bool v) {
            setter(v);
            save();
        }, container->lifetime());
    };

    Ui::AddSubsectionTitle(container, rpl::single(QString("Sathgram — Визуал профиля")));
    addToggle("Приписка sathgram возле ника (под тему)", _showBadge, [this](bool v) { _showBadge = v; });
    addToggle("Баланс карты / TON Wallet в профиле", _fakeWallet, [this](bool v) { _fakeWallet = v; });
    addToggle("Витрина коллекционных NFT в профиле", _fakeNft, [this](bool v) { _fakeNft = v; });

    Ui::AddDivider(container);
    Ui::AddSubsectionTitle(container, rpl::single(QString("Sathgram — Функции Swiftgram")));
    addToggle("Чтение удаленных сообщений (Anti-Delete)", _saveDeleted, [this](bool v) { _saveDeleted = v; });
    addToggle("Показывать ID пользователя / канала", _showPeerId, [this](bool v) { _showPeerId = v; });
    addToggle("Подтверждение перед звонком", _confirmCalls, [this](bool v) { _confirmCalls = v; });
    addToggle("Скрыть панель историй (Stories)", _hideStories, [this](bool v) { _hideStories = v; });
    addToggle("Отключить автопереход на след. канал", _disableNextChannel, [this](bool v) { _disableNextChannel = v; });
}

void Mod::drawBadge(QPainter &p, int leftX, int topY, int lineHeight) const {
    if (!_showBadge) return;

    const QString text = "sathgram";
    QFont font = st::semiboldFont->f;
    font.setPixelSize(11);
    p.setFont(font);

    QFontMetrics fm(font);
    const int w = fm.horizontalAdvance(text) + 12;
    const int h = 18;
    const int y = topY + (lineHeight - h) / 2;

    QColor bg = st::windowActiveTextFg->c;
    bg.setAlpha(35);

    p.setRenderHint(QPainter::Antialiasing, true);
    p.setBrush(bg);
    p.setPen(QPen(st::windowActiveTextFg->c, 1));
    p.drawRoundedRect(QRect(leftX, y, w, h), 6, 6);

    p.setPen(st::windowActiveTextFg->c);
    p.drawText(QRect(leftX, y, w, h), Qt::AlignCenter, text);
}

void Mod::buildProfileWidgets(not_null<Ui::VerticalLayout*> content, not_null<PeerData*> peer) const {
    auto addLine = [&](const QString &label, const QString &val) {
        content->add(object_ptr<Ui::SettingsButton>(
            content,
            rpl::single(label + ": " + val),
            st::settingsButtonNoIcon
        ));
    };

    if (_showPeerId) {
        addLine("Telegram ID", QString::number(peer->id.value));
    }

    if (!peer->isSelf()) return;

    if (_fakeWallet) {
        addLine("Баланс карты / TON Wallet", _balanceText);
    }

    if (_fakeNft) {
        Ui::AddSubsectionTitle(content, rpl::single(QString("Коллекция NFT (%1 шт.)").arg(_nftCount)));
        for (int i = 1; i <= std::min(_nftCount, 6); ++i) {
            addLine(
                QString("Collectible NFT #%1").arg(1000 + i * 73),
                QString("Редкий экземпляр • TON")
            );
        }
    }
}

} // namespace Sathgram
